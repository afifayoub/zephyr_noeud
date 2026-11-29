#include <zephyr/ztest.h>
#include "codec.h"

ZTEST(codec,test_encode_seq_4999){
    struct sample s = {.seq = 4999, .value = 29};

    uint8_t out[can_payload_len];

    encode_can_payload(&s,out);

    zassert_equal(out[0],0x87, "poids faible de 4999");
    zassert_equal(out[1],0x13, "poids fort de 4999");
    zassert_equal(out[2],29, "valeur");

}

ZTEST(codec,test_encode_seq_255){
    struct sample s= {.seq = 255, .value =20};
    uint8_t out[can_payload_len];

    encode_can_payload(&s, out);

    zassert_equal(out[0],0xFF, "poids faible de 255");
    zassert_equal(out[1],0x00, "poids fort de 255");
}


ZTEST(codec,test_encode_seq_256){
    struct sample s= {.seq = 256, .value =20};
    uint8_t out[can_payload_len];

    encode_can_payload(&s, out);

    zassert_equal(out[0],0x00, "poids faible de 256");
    zassert_equal(out[1],0x01, "poids fort de 256");
}

ZTEST_SUITE(codec,NULL,NULL,NULL,NULL,NULL);

