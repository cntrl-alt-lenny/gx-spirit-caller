/* WcmWmcbDisconnect: 5-way jump-table dispatch on self->kind (offset 2). */

#include <nitro/wcm.h>

struct S0207a458 {
    unsigned char pad_00[0x2];
    unsigned short kind; /* 0x2 */
};

extern int WcmNotify(int a, void *b, int c, int d);
extern void *data_021a07ac;

void WcmWmcbDisconnect(struct S0207a458 *self) {
    switch (self->kind) {
    case 0:
        if (*(int *)((char *)data_021a07ac + 0x2260) == 0xc) {
            WcmSetPhase(0xa);
            WcmWmReset();
        } else {
            *(short *)((char *)data_021a07ac + 0x2282) = 0;
            WcmSetPhase(3);
            WcmNotify(0, (char *)data_021a07ac + 0x2140, 0, 0x83d);
        }
        break;
    case 1:
    case 3:
        WcmSetPhase(0xa);
        WcmWmReset();
        break;
    case 2:
    case 4:
    default:
        WcmSetPhase(0xb);
        WcmNotify(7, (char *)data_021a07ac + 0x2140, 0, 0x84f);
        break;
    }
}
