#ifndef CODEC_H
#define CODEC_H

#include <stdint.h>
#include "sample.h"

#define can_payload_len 4

void encode_can_payload(const struct sample *s, uint8_t out[can_payload_len]);

void decode_can_payload(const uint8_t in[can_payload_len], struct sample *s);

#endif