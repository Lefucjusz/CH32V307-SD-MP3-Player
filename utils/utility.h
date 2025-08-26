#pragma once

#include <string.h>
#include <strings.h>
#include <stdbool.h>
#include <stdint.h>

#define BITS_TO_KBITS(x) ((x) / 1000)
#define KBITS_TO_BYTES(x) ((1000 * (x)) / 8)

#define MIN(x, y) ((x) < (y) ? (x) : (y))
#define MAX(x, y) ((x) > (y) ? (x) : (y))

#define CLAMP(val, min, max) MIN(max, MAX(val, min))
#define MAP(x, in_min, in_max, out_min, out_max) (((x) - (in_min)) * ((out_min) - (out_max)) / ((in_min) - (in_max)) + (out_min))

#define ARRAY_COUNT(x) (sizeof(x) / sizeof((x)[0]))

inline static bool is_extension(const char *filename, const char *ext)
{
    const char *dot_ptr = strrchr(filename, '.');
    return ((dot_ptr != NULL) && (strcasecmp(dot_ptr, ext) == 0));
}
