/* Sets up the cipher of the server list from a key: shuffles the table of 256 bytes, then takes the
 * five start values behind it from the table. Without a key the default state is used. */
#include "game/gs_encoding.h"

/* Declared with int and not with bytes: only to match. */
extern int GsServerList_PickKeyedIndex(unsigned char *table, int limit, unsigned char *key,
                          unsigned int length, unsigned char *state, int *index);

void GsCipher_InitState(unsigned char *sbox, unsigned char *key, unsigned int keylen) {
    int i;
    int j;
    int keyIndex;
    unsigned char state;

    if (keylen < 1) {
        GsCipher_InitDefaultState(sbox);
        return;
    }

    for (i = 0; i < 0x100; i++) {
        sbox[i] = (unsigned char)i;
    }

    keyIndex = 0;
    state = 0;

    for (j = 0xff; j >= 0; j--) {
        int swapIndex = GsServerList_PickKeyedIndex(sbox, j, key, keylen, &state, &keyIndex);
        unsigned char current = sbox[j];
        unsigned char replacement = sbox[swapIndex];
        sbox[j] = replacement;
        sbox[swapIndex] = current;
    }

    sbox[0x100] = sbox[1];
    sbox[0x101] = sbox[3];
    sbox[0x102] = sbox[5];
    sbox[0x103] = sbox[7];
    sbox[0x104] = sbox[state];
    state = 0;
    keyIndex = 0;
}
