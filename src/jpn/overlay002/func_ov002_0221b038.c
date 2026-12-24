/* func_ov002_0221b038: gate function with per-player+row table lookups.
 *  - if BIT2(field_04), return 0.
 *  - out = Ov002_IsTargetStillThere(p, 0, &buf); if 0, return 0.
 *  - b0 = buf & 0xff (byte 0); bit0 = b0 & 1; b1 = byte 1 of buf.
 *  - if !LOW13(cf08c[bit0][b1].f30), return 0.
 *  - if !cf0c4[bit0][b1] (u16), return 0.
 *  - r5 = (field_00==0x138d) ? Ov002_GetSlotAttack(b0,b1) : 0x3e8;
 *  - func_ov002_021e2a4c();
 *  - if (func_ov002_0220e428(p)) { df728(p,!bit0_of_f02,r5); df728(p,bit0_of_f02,r5); }
 *  - func_ov002_021e2b6c(); return 0.
 *
 * Bitfield extraction uses the original's exact shift-pair widths.
 */
#include "ov002_core.h"

#define BIT2(x)  (((unsigned)((x) << 29)) >> 31)
#define BIT0(x)  (((unsigned)((x) << 31)) >> 31)
#define LOW13(x) (((unsigned)((x) << 19)) >> 19)

typedef struct {
    unsigned short field_00;
    unsigned short field_02;
    unsigned short field_04;
} arg_0221b128_t;

extern int  Ov002_IsTargetStillThere(void *self, int flag, int *outPtr);
extern int  Ov002_GetSlotAttack(int a, int b);
extern int  func_ov002_0220e428(void *self);
extern int Ov002_DealEffectDamage(void *p, int flag, int val);

int func_ov002_0221b038(arg_0221b128_t *p) {
    int buf;
    unsigned short half;
    int b0, bit0, b1;
    int r5;
    int lowval;
    unsigned short tabval;

    if (BIT2(p->field_04)) {
        return 0;
    }

    if (!Ov002_IsTargetStillThere(p, 0, &buf)) {
        goto ret0;
    }

    b0 = buf & 0xff;
    bit0 = b0 & 1;
    half = (unsigned short)buf;
    b1 = (half >> 8) & 0xff;

    lowval = LOW13(*(volatile unsigned int *)((data_ov002_022cf08c + bit0 * 0x868 + 0x30) + b1 * 20));
    if (!lowval) {
        goto ret0;
    }

    tabval = *(unsigned short *)(data_ov002_022cf0c4 + bit0 * 0x868 + b1 * 20);
    if (!tabval) {
        goto ret0;
    }

    if (p->field_00 == 0x138d) {
        r5 = Ov002_GetSlotAttack(b0, b1);
    } else {
        r5 = 0x3e8;
    }

    func_ov002_021e2a4c();

    if (func_ov002_0220e428(p)) {
        Ov002_DealEffectDamage(p, 1 - BIT0(p->field_02), r5);
        Ov002_DealEffectDamage(p, BIT0(p->field_02), r5);
    }

    func_ov002_021e2b6c();
    return 0;

ret0:
    return 0;
}
