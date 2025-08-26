/*
 * decoder.h
 *
 *  Created on: Oct 4, 2023
 *      Author: lefucjusz
 */

#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include "decoder_interface.h"

const struct decoder_interface_t *decoder_get_interface(const char *filename);

#ifdef __cplusplus
}
#endif