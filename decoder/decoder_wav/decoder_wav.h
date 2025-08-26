/*
 * decoder_wav.h
 *
 *  Created on: Oct 4, 2023
 *      Author: lefucjusz
 */

#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include "decoder_interface.h"

const struct decoder_interface_t *decoder_wav_get_interface(void);

#ifdef __cplusplus
}
#endif
