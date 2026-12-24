#pragma thumb on
#include "ov004_aoss.h"

/* Makes the pad of one round from the key. */
void Ov004_MakeAossPad(int round, s8 *pad, int size, const s8 *key, int keyLength) {
    int half = size / 2;
    int k = round % keyLength;
    int i;

    for (i = 0; i < half; i++) {
        pad[i] = i;
        pad[i] = pad[i] ^ key[k++];
        if (k >= keyLength) {
            k = 0;
        }
    }
}
