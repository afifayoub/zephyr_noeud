#include "codec.h"

void encode_can_payload(const struct sample *s, uint8_t out[can_payload_len]){
    out[0] = s->seq & 0xFF;
    out[1] = (s->seq >> 8) &0xFF;
    out[2] = s->value;
}