#pragma once
#include <stddef.h>
#include <stdint.h>
// Unpacks raw DEFLATE data (no zlib header). Returns the number of bytes written, 0 on bad data.
size_t inflateRaw(const uint8_t *src, size_t srcLen, uint8_t *dst, size_t dstLen);
