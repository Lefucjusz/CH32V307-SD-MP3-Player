#pragma once

typedef enum
{
	BIQUAD_1ST_ORDER_LOWPASS,
	BIQUAD_1ST_ORDER_HIGHPASS,
	BIQUAD_1ST_ORDER_ALLPASS,
	BIQUAD_2ND_ORDER_LOWPASS,
	BIQUAD_2ND_ORDER_HIGHPASS,
	BIQUAD_2ND_ORDER_BANDPASS,
	BIQUAD_2ND_ORDER_BANDSTOP,
	BIQUAD_TYPE_COUNT
} biquad_filter_type_t;

typedef struct
{
	biquad_filter_type_t type;
	float fc;
	float fs;
	float q;
	struct {
		float a1;
		float a2;
		float b0;
		float b1;
		float b2;
	} coeffs;
	struct {
		float xn_z1;
		float xn_z2;
		float yn_z1;
		float yn_z2;
	} state;
} biquad_t;

int biquad_init(biquad_t *biquad, biquad_filter_type_t type, float fc, float fs, float q);

float biquad_process(biquad_t *biquad, float sample);

int biquad_reset_state(biquad_t *biquad);
