#include "player.h"
#include <biquad.h>
#include <decoder.h>
#include <i2s.h>
#include <utility.h>
#include <ch32v30x.h>
#include <math.h>
#include <errno.h>

#define PLAYER_BUFFER_SIZE_SAMPLES (PLAYER_BUFFER_SIZE_FRAMES * PLAYER_CHANNELS_NUM)

#define PLAYER_HP_CUTOFF_FREQ_HZ 110.0f
#define PLAYER_HP_Q M_SQRT1_2 // Q = 1/sqrt(2) -> Butterworth filter

typedef enum
{
	BUFFER_REQ_NONE,
	BUFFER_REQ_FIRST_HALF,
	BUFFER_REQ_SECOND_HALF
} player_buffer_req_t;

typedef struct
{
	int16_t dma_buffer[PLAYER_BUFFER_SIZE_SAMPLES];
	volatile player_buffer_req_t buffer_req;
	player_state_t state;
	float volume;
	const struct decoder_interface_t *decoder;
	biquad_t filter_left;
	biquad_t filter_right;
} player_ctx_t;

static player_ctx_t ctx;

// #define USE_FILTER

static void player_filter_and_scale_volume(int16_t *buffer, size_t frames_count)
{
    for (size_t i = 0; i < frames_count; ++i) {
#ifdef USE_FILTER
    	buffer[2 * i] = biquad_process(&ctx.filter_left, buffer[2 * i]) * ctx.volume;
    	buffer[2 * i + 1] = biquad_process(&ctx.filter_right, buffer[2 * i + 1]) * ctx.volume;
#else
		buffer[2 * i] *= ctx.volume;
		buffer[2 * i + 1] *= ctx.volume;
#endif
    }
}

void player_init(void)
{
	ctx.buffer_req = BUFFER_REQ_NONE;
	ctx.state = PLAYER_STOPPED;
}

int player_start(const char *path)
{
	/* Sanity check */
	if (path == NULL) {
		return -EINVAL;
	}

	/* Stop playback if not stopped */
	if (ctx.state != PLAYER_STOPPED) {
		player_stop();
	}

	/* Get decoder interface */
	ctx.decoder = decoder_get_interface(path);
	if (ctx.decoder == NULL) {
		return -ENOTSUP;
	}

	/* Initialize decoder */
	const bool status = ctx.decoder->init(path);
	if (!status) {
		return -EIO;
	}

	/* Set proper sample rate */
	const uint32_t pcm_sample_rate = ctx.decoder->get_sample_rate();
	i2s_tx_init(ctx.dma_buffer, ARRAY_COUNT(ctx.dma_buffer), pcm_sample_rate);

	/* Configure filters */
	biquad_init(&ctx.filter_left, BIQUAD_2ND_ORDER_HIGHPASS, PLAYER_HP_CUTOFF_FREQ_HZ, pcm_sample_rate, PLAYER_HP_Q);
	biquad_init(&ctx.filter_right, BIQUAD_2ND_ORDER_HIGHPASS, PLAYER_HP_CUTOFF_FREQ_HZ, pcm_sample_rate, PLAYER_HP_Q);

	/* Fill buffer with frames */
	const size_t frames_read = ctx.decoder->read_pcm_frames(ctx.dma_buffer, PLAYER_BUFFER_SIZE_FRAMES);
	if (frames_read == 0) {
		ctx.decoder->deinit();
		return -EIO;
	}
	player_filter_and_scale_volume(ctx.dma_buffer, frames_read);

	/* Start DMA */
	i2s_tx_start();

	ctx.state = PLAYER_PLAYING;
	return 0;
}

void player_pause(void)
{
	if (ctx.state != PLAYER_PLAYING) {
		return;
	}

	i2s_tx_stop();
	ctx.state = PLAYER_PAUSED;
}

void player_resume(void)
{
	if (ctx.state != PLAYER_PAUSED) {
		return;
	}

	i2s_tx_start();
	ctx.state = PLAYER_PLAYING;
}

void player_stop(void)
{
	if (ctx.state == PLAYER_STOPPED) {
		return;
	}

	i2s_tx_stop();
	if (ctx.decoder != NULL) {
		ctx.decoder->deinit();
	}

	ctx.buffer_req = BUFFER_REQ_NONE;
	ctx.state = PLAYER_STOPPED;
}

void player_set_volume(int8_t volume)
{
	if (volume == 0) {
		ctx.volume = 0.0f;
		return;
	}

	const float volume_normalized = volume / (float)PLAYER_VOLUME_MAX;
	const float a = 1e-3f;
	const float b = 6.908f;
	ctx.volume = CLAMP(a * expf(b * volume_normalized), 0.0f, 1.0f);
}

player_state_t player_get_state(void)
{
	return ctx.state;
}

size_t player_get_pcm_frames_played(void)
{
	if (ctx.decoder != NULL) {
		return ctx.decoder->get_pcm_frames_played();
	}
	return 0;
}

size_t player_get_pcm_frames_total(void)
{
	if (ctx.decoder != NULL) {
		return ctx.decoder->get_pcm_frames_total();
	}
	return 0;
}

uint32_t player_get_pcm_sample_rate(void)
{
	if (ctx.decoder != NULL) {
		return ctx.decoder->get_sample_rate();
	}
	return 0;
}

uint32_t player_get_current_bitrate(void)
{
	if (ctx.decoder != NULL) {
		return ctx.decoder->get_current_bitrate();
	}
	return 0;
}

void player_task(void)
{
	if ((ctx.state != PLAYER_PLAYING) || (ctx.buffer_req == BUFFER_REQ_NONE)) {
		return;
	}

	size_t frames_read = 0;

	switch (ctx.buffer_req) {
		case BUFFER_REQ_FIRST_HALF:
			frames_read = ctx.decoder->read_pcm_frames(ctx.dma_buffer, PLAYER_BUFFER_SIZE_FRAMES / 2);
			player_filter_and_scale_volume(ctx.dma_buffer, frames_read);
			ctx.buffer_req = BUFFER_REQ_NONE;
			break;

		case BUFFER_REQ_SECOND_HALF:
			frames_read = ctx.decoder->read_pcm_frames(&ctx.dma_buffer[PLAYER_BUFFER_SIZE_SAMPLES / 2], PLAYER_BUFFER_SIZE_FRAMES / 2);
			player_filter_and_scale_volume(&ctx.dma_buffer[PLAYER_BUFFER_SIZE_SAMPLES / 2], frames_read);
			ctx.buffer_req = BUFFER_REQ_NONE;
			break;

		default:
			break;
	}

	if (frames_read == 0) {
		player_stop();
	}
}

void DMA1_Channel5_IRQHandler(void)
{
	/* Half transfer completed */
	if (DMA_GetITStatus(DMA1_IT_HT5)) {
		DMA_ClearITPendingBit(DMA1_IT_HT5);
		ctx.buffer_req = BUFFER_REQ_FIRST_HALF;
	}
	
	/* Full transfer completed */
	if (DMA_GetITStatus(DMA1_IT_TC5)) {
		DMA_ClearITPendingBit(DMA1_IT_TC5);
		ctx.buffer_req = BUFFER_REQ_SECOND_HALF;
	}
}
