#include "../game/cps.h"

void CPSi_rc4_crypt(CpsRc4 *ctx, unsigned char *data, int length) {
    int offset;
    unsigned char i = ctx->i, j = ctx->j;
    unsigned char *table = ctx->table;

    for (offset = 0; offset < length; offset++) {
        unsigned char a, b;

        i++;
        a = table[i];
        j += a;
        b = table[j];
        table[i] = b;
        table[j] = a;
        data[offset] ^= table[(unsigned char)(a + b)];
    }
    ctx->i = i;
    ctx->j = j;
}
