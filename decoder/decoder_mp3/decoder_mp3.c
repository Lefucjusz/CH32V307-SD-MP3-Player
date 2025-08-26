/*
 * decoder_mp3.c
 *
 *  Created on: Oct 4, 2023
 *      Author: lefucjusz
 */

#include "decoder_mp3.h"
#include "decoder_interface.h"
#include <utility.h>

#define USE_HELIX

#ifdef USE_HELIX
#include <helix_mp3.h>
#else
#define DR_MP3_IMPLEMENTATION
#define DR_MP3_NO_SIMD
#include <dr_mp3.h>
#endif

/* Internal context */
struct decoder_ctx_t
{
#ifdef USE_HELIX
	helix_mp3_t mp3;
#else
	drmp3 mp3;
#endif
	struct decoder_interface_t interface;
};

static struct decoder_ctx_t ctx;

/* Internal functions */
static bool decoder_init(const char *path)
{
#ifdef USE_HELIX
	const int err = helix_mp3_init_file(&ctx.mp3, path);
	if (err) {
		return false;
	}
	return true;
#else
	if (drmp3_init_file(&ctx.mp3, path, NULL) != DRMP3_TRUE) {
		return false;
	}
	return true;
#endif
}

static void decoder_deinit(void)
{
#ifdef USE_HELIX
	helix_mp3_deinit(&ctx.mp3);
#else
	drmp3_uninit(&ctx.mp3);
#endif
}

static size_t decoder_read_pcm_frames(int16_t *buffer, size_t frames_to_read)
{
#ifdef USE_HELIX
	return helix_mp3_read_pcm_frames_s16(&ctx.mp3, buffer, frames_to_read);
#else
	return drmp3_read_pcm_frames_s16(&ctx.mp3, frames_to_read, buffer);
#endif
}

static size_t decoder_get_pcm_frames_played(void)
{
#ifdef USE_HELIX
	return helix_mp3_get_pcm_frames_decoded(&ctx.mp3);
#else
	return ctx.mp3.currentPCMFrame;
#endif
}

static size_t decoder_get_pcm_frames_total(void)
{
	return 0; // The value is not available without decoding whole file
}

static uint32_t decoder_get_sample_rate(void)
{
#ifdef USE_HELIX
	return helix_mp3_get_sample_rate(&ctx.mp3);
#else
	return ctx.mp3.sampleRate;
#endif
}

static uint32_t decoder_get_current_bitrate(void)
{
#ifdef USE_HELIX
	return helix_mp3_get_bitrate(&ctx.mp3);
#else
	return ctx.mp3.mp3FrameBitrate;
#endif
}

/* API */
const struct decoder_interface_t *decoder_mp3_get_interface(void)
{
	ctx.interface.init = decoder_init;
	ctx.interface.deinit = decoder_deinit;
	ctx.interface.read_pcm_frames = decoder_read_pcm_frames;
	ctx.interface.get_pcm_frames_played = decoder_get_pcm_frames_played;
	ctx.interface.get_pcm_frames_total = decoder_get_pcm_frames_total;
	ctx.interface.get_sample_rate = decoder_get_sample_rate;
	ctx.interface.get_current_bitrate = decoder_get_current_bitrate;

	return &ctx.interface;
}
