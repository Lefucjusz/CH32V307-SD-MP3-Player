#include "biquad.h"
#include <errno.h>
#include <math.h>
#include <float.h>
#include <stddef.h>

/*
 * First-order filter equations are derived from continuous-time prototype filters
 * using the bilinear transform with frequency pre-warping.
 *
 * Second-order filter equations are based on Robert Bristow-Johnson's
 * "Audio EQ Cookbook".
 */

static void biquad_init_1st_lpf(biquad_t *biquad)
{
	const float k = 1.0f / tanf(M_PI * biquad->fc / biquad->fs);

	biquad->coeffs.b0 = 1.0f / (1.0f + k);
	biquad->coeffs.b1 = 1.0f / (1.0f + k);
	biquad->coeffs.b2 = 0.0f;
	biquad->coeffs.a1 = (1.0f - k) / (1.0f + k);
	biquad->coeffs.a2 = 0.0f;
}

static void biquad_init_1st_hpf(biquad_t *biquad)
{
	const float k = 1.0f / tanf(M_PI * biquad->fc / biquad->fs);

	biquad->coeffs.b0 = k / (1.0f + k);
	biquad->coeffs.b1 = -k / (1.0f + k);
	biquad->coeffs.b2 = 0.0f;
	biquad->coeffs.a1 = (1.0f - k) / (1.0f + k);
	biquad->coeffs.a2 = 0.0f;
}

static void biquad_init_1st_apf(biquad_t *biquad)
{
	const float k = 2.0f * tanf(M_PI * biquad->fc / biquad->fs);

	biquad->coeffs.b0 = (-2.0f + k) / (2.0f + k);
	biquad->coeffs.b1 = 1.0f;
	biquad->coeffs.b2 = 0.0f;
	biquad->coeffs.a1 = biquad->coeffs.b0;
	biquad->coeffs.a2 = 0.0f;
}

static void biquad_init_2nd_lpf(biquad_t *biquad)
{
	const float w0 = 2.0f * M_PI * biquad->fc / biquad->fs;
	const float s = sinf(w0);
	const float c = cosf(w0);
	const float alpha = s / (2.0f *  biquad->q);
	const float a0 = 1.0f + alpha;

	biquad->coeffs.b0 = ((1.0f - c) / 2.0f) / a0;
	biquad->coeffs.b1 = (1.0f - c) / a0;
	biquad->coeffs.b2 = ((1.0f - c) / 2.0f) / a0;
	biquad->coeffs.a1 = (-2.0f * c) / a0;
	biquad->coeffs.a2 = (1.0f - alpha) / a0;
}

static void biquad_init_2nd_hpf(biquad_t *biquad)
{
	const float w0 = 2.0f * M_PI * biquad->fc / biquad->fs;
	const float s = sinf(w0);
	const float c = cosf(w0);
	const float alpha = s / (2.0f *  biquad->q);
	const float a0 = 1.0f + alpha;

	biquad->coeffs.b0 = ((1.0f + c) / 2.0f) / a0;
	biquad->coeffs.b1 = (-(1.0f + c)) / a0;
	biquad->coeffs.b2 = ((1.0f + c) / 2.0f) / a0;
	biquad->coeffs.a1 = (-2.0f * c) / a0;
	biquad->coeffs.a2 = (1.0f - alpha) / a0;
}

static void biquad_init_2nd_bpf(biquad_t *biquad)
{
	const float w0 = 2.0f * M_PI * biquad->fc / biquad->fs;
	const float s = sinf(w0);
	const float c = cosf(w0);
	const float alpha = s / (2.0f *  biquad->q);
	const float a0 = 1.0f + alpha;

	biquad->coeffs.b0 = alpha / a0;
	biquad->coeffs.b1 = 0.0f;
	biquad->coeffs.b2 = -alpha / a0;
	biquad->coeffs.a1 = (-2.0f * c) / a0;
	biquad->coeffs.a2 = (1.0f - alpha) / a0;
}

static void biquad_init_2nd_bsf(biquad_t *biquad)
{
	const float w0 = 2.0f * M_PI * biquad->fc / biquad->fs;
	const float s = sinf(w0);
	const float c = cosf(w0);
	const float alpha = s / (2.0f *  biquad->q);
	const float a0 = 1.0f + alpha;

	biquad->coeffs.b0 = 1.0f / a0;
	biquad->coeffs.b1 = (-2.0f * c) / a0;
	biquad->coeffs.b2 = 1.0f / a0;
	biquad->coeffs.a1 = (-2.0f * c) / a0;
	biquad->coeffs.a2 = (1.0f - alpha) / a0;
}

int biquad_init(biquad_t *biquad, biquad_filter_type_t type, float fc, float fs, float q)
{
	if (biquad == NULL) {
		return -EINVAL;
	}

	if ((type < 0) || (type >= BIQUAD_TYPE_COUNT)) {
		return -EINVAL;
	}

	if ((fc <= 0) || (fs <= 0) || (q <= 0)) {
		return -EINVAL;
	}

	biquad->type = type;
	biquad->fc = fc;
	biquad->fs = fs;
	biquad->q = q;

	switch (biquad->type) {
		case BIQUAD_1ST_ORDER_LOWPASS:
			biquad_init_1st_lpf(biquad);
			break;
		case BIQUAD_1ST_ORDER_HIGHPASS:
			biquad_init_1st_hpf(biquad);
			break;
		case BIQUAD_1ST_ORDER_ALLPASS:
			biquad_init_1st_apf(biquad);
			break;
		case BIQUAD_2ND_ORDER_LOWPASS:
			biquad_init_2nd_lpf(biquad);
			break;
		case BIQUAD_2ND_ORDER_HIGHPASS:
			biquad_init_2nd_hpf(biquad);
			break;
		case BIQUAD_2ND_ORDER_BANDPASS:
			biquad_init_2nd_bpf(biquad);
			break;
		case BIQUAD_2ND_ORDER_BANDSTOP:
			biquad_init_2nd_bsf(biquad);
			break;
		default:
			break;
	}

	biquad_reset_state(biquad);

	return 0;
}

float biquad_process(biquad_t *biquad, float sample)
{
	if (biquad == NULL) {
		return NAN;
	}

	const float xn = sample;
	const float yn = (biquad->coeffs.b0 * xn) +
					 (biquad->coeffs.b1 * biquad->state.xn_z1) +
					 (biquad->coeffs.b2 * biquad->state.xn_z2) -
					 (biquad->coeffs.a1 * biquad->state.yn_z1) -
					 (biquad->coeffs.a2 * biquad->state.yn_z2);

	biquad->state.xn_z2 = biquad->state.xn_z1;
	biquad->state.xn_z1 = xn;

	biquad->state.yn_z2 = biquad->state.yn_z1;
	biquad->state.yn_z1 = yn;

	return yn;
}

int biquad_reset_state(biquad_t *biquad)
{
	if (biquad == NULL) {
		return -EINVAL;
	}

	biquad->state.xn_z1 = 0.0f;
	biquad->state.xn_z2 = 0.0f;
	biquad->state.yn_z1 = 0.0f;
	biquad->state.yn_z2 = 0.0f;

	return 0;
}
