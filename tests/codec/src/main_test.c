#include <zephyr/ztest.h>
#include "codec.h"

ZTEST(codec,test_encode_seq_4999){
    struct sample s = {.seq = 4999, .value = 29};

    uint8_t out[can_payload_len];

    encode_can_payload(&s,out);

    zassert_equal(out[0],0x87, "poids faible de 4999");
    zassert_equal(out[1],0x13, "poids fort de 4999");
    zassert_equal(out[2],29, "poids faible de la valeur");
    zassert_equal(out[3],0x00, "poids fort de la valeur");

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

ZTEST(codec, test_negatif)
{
	struct sample s = {.seq = 1, .value = -5};
	struct sample trouve;
	uint8_t out[can_payload_len];

	encode_can_payload(&s, out);
	decode_can_payload(out, &trouve);

	zassert_equal(trouve.value, -5, "attendu -5, trouve %d", trouve.value);
}

ZTEST(codec, test_encode_negatif_octets)
{
	struct sample s = {.seq = 1, .value = -5};
	uint8_t out[can_payload_len];

	encode_can_payload(&s, out);

	/* -5 = 0xFFFB en complement a deux, poids faible en premier */
	zassert_equal(out[2], 0xFB, "poids faible de -5");
	zassert_equal(out[3], 0xFF, "poids fort de -5");
}

ZTEST(codec, test_bornes_value)
{
	const int32_t values[] = {INT16_MIN, -256, -1, 256, INT16_MAX};

	for (size_t i = 0; i < ARRAY_SIZE(values); i++) {
		struct sample origin = {.seq = 1, .value = values[i]};
		struct sample trouve;
		uint8_t trame[can_payload_len];

		encode_can_payload(&origin, trame);
		decode_can_payload(trame, &trouve);

		zassert_equal(trouve.value, origin.value,
			      "attendu %d, trouve %d", origin.value, trouve.value);
	}
}

ZTEST_SUITE(codec,NULL,NULL,NULL,NULL,NULL);

