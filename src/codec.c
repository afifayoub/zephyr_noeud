#include "codec.h"

void encode_can_payload(const struct sample *s, uint8_t out[can_payload_len]){
    out[0] = s->seq & 0xFF;
    out[1] = (s->seq >> 8) &0xFF;
    out[2] = s->value & 0xFF;
    out[3] = (s->value >> 8) & 0xFF;
}

void decode_can_payload(const uint8_t in[can_payload_len], struct sample *s){
    s->seq = in[0] | ((uint32_t) in[1] << 8);
    s->value = (int16_t)(in[2] | (in[3] << 8));
}