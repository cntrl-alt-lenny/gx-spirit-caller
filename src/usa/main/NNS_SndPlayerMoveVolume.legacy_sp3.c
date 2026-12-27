#include <nnsys/snd.h>

typedef struct InnerE54Full {
    char _pad_00[0x1c];
    short field_1c; /* +0x1c (passed by address) */
    char _pad_1e[0x2c - 0x1e];
    unsigned char byte_2c; /* +0x2c */
} InnerE54Full;

typedef struct EntE54 {
    InnerE54Full *field_0; /* +0x00 */
} EntE54;

void NNS_SndPlayerMoveVolume(EntE54 *p, int arg1, int arg2) {
    InnerE54Full *q = p->field_0;

    if (q == 0) {
        return;
    }
    if (q->byte_2c == 2) {
        return;
    }
    NNSi_SndFaderSet(&q->field_1c, arg1 << 8, arg2);
}
