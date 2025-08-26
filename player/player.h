
#pragma once

#include <stdint.h>
#include <stddef.h>

#define PLAYER_BUFFER_SIZE_FRAMES (1024 * 8)
#define PLAYER_CHANNELS_NUM 2

#define PLAYER_VOLUME_MIN 0
#define PLAYER_VOLUME_MAX 100 // %

typedef enum
{
	PLAYER_STOPPED,
	PLAYER_PAUSED,
	PLAYER_PLAYING
} player_state_t;

void player_init(void);

int player_start(const char *path);
void player_pause(void);
void player_resume(void);
void player_stop(void);

void player_set_volume(int8_t volume);

player_state_t player_get_state(void);
size_t player_get_pcm_frames_played(void);
size_t player_get_pcm_frames_total(void);
uint32_t player_get_pcm_sample_rate(void);
uint32_t player_get_current_bitrate(void);

void player_task(void);

void DMA1_Channel5_IRQHandler(void) __attribute__((interrupt));
