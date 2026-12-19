#include "codec.h"

void encode_can_payload(const struct sample *s, uint8_t out[can_payload_len]){
    out[0] = s->seq & 0xFF;
    out[1] = (s->seq >> 8) &0xFF;
    out[2] = s->value;
}

void decode_can_payload(const uint8_t in[can_payload_len], struct sample *s){
    s->seq = in[0] | ((uint32_t) in[1] << 8);
    s->value = in[2];
}