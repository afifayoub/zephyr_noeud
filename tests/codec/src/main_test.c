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


ZTEST(codec, test_decode_4999){
    uint8_t in[can_payload_len]= {0x87,0x13,0x1D};
    struct sample s;

    decode_can_payload(in, &s);
    zassert_equal(s.seq,4999,"decode seq 4999");
    zassert_equal(s.value,29,"decode value 29");
}

ZTEST(codec, test_encode_decode_simple){
    struct sample s_original = {.seq = 4999, .value = 29};
    struct sample s_trouvee;

    uint8_t trame[can_payload_len];

    encode_can_payload(&s_original,trame);
    decode_can_payload(trame,&s_trouvee);
    zassert_equal(s_trouvee.seq,s_original.seq,"seq differente");
    zassert_equal(s_trouvee.value,s_original.value,"value differente");
}


ZTEST(codec, test_complet_encode_decode)
{
	const uint32_t seqs[] = {0, 1, 255, 256, 4999, 65535};
	const int32_t values[] = {0, 20, 21, 29, 255};

	for (size_t i = 0; i < ARRAY_SIZE(seqs); i++) {
		for (size_t j = 0; j < ARRAY_SIZE(values); j++) {
			struct sample origin = {.seq = seqs[i], .value = values[j]};
			struct sample trouve;
			uint8_t trame[can_payload_len];

			encode_can_payload(&origin, trame);
			decode_can_payload(trame, &trouve);

			zassert_equal(trouve.seq, origin.seq,
				      "seq differente pour seq=%u value=%d", origin.seq, origin.value);
			zassert_equal(trouve.value, origin.value,
				      "value differente pour seq=%u value=%d", origin.seq, origin.value);
		}
	}
}

ZTEST_SUITE(codec,NULL,NULL,NULL,NULL,NULL);

