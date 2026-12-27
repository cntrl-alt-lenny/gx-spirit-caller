/* func_02045828: rebuild a 2-callback + 2-byte registration struct and
 * hand it to DwcAp_InitConnection; two distinct early-exit guards.
 *
 *   if (data_0219dad0 == 0) goto null_case;      -- branches to a block
 *                                                     physically at the
 *                                                     function's END (C-72)
 *   if (data_0219dad0->field_4 != 1) return;         -- trivial predicated
 *                                                        early return
 *   memset(&localBuf, 0, 0xc);
 *   localBuf = { func_020454cc, Dwc_FreeMemory,
 *                (u8)data_0219dad0->field_8, (u8)data_0219dad0->field_a };
 *   data_0219dad0->field_4 = 2;
 *   if (DwcAp_InitConnection(&localBuf, 2) != 0) Dwc_SetError(9, ~5);
 *   return;
 * null_case:
 *   Dwc_SetError(9, ~3);
 */

#include <nitro/mi.h>

struct S0219dad0 {
    unsigned char pad_00[0x4];
    unsigned short field_4; /* 0x4 */
    unsigned char pad_06[0x8 - 0x6];
    unsigned short field_8; /* 0x8 */
    unsigned short field_a; /* 0xa */
};

struct LocalBuf02045828 {
    void *(*cb1)(int, int);
    void (*cb2)(int, void *, int);
    unsigned char b1;
    unsigned char b2;
    unsigned char pad[2];
};

extern struct S0219dad0 *data_0219dad0;
extern void *func_020454cc(int arg0, int arg1);
extern void Dwc_FreeMemory(int a, void *b, int c);
extern int DwcAp_InitConnection(void *settings);
extern void Dwc_SetError(int a0, int a1);

void func_02045828(void) {
    struct LocalBuf02045828 localBuf;

    if (data_0219dad0 == 0) {
        goto null_case;
    }
    if (data_0219dad0->field_4 != 1) {
        return;
    }

    MI_CpuFill8(&localBuf, 0, 0xc);
    localBuf.b1 = (unsigned char)data_0219dad0->field_8;
    localBuf.b2 = (unsigned char)data_0219dad0->field_a;
    localBuf.cb1 = func_020454cc;
    localBuf.cb2 = Dwc_FreeMemory;
    data_0219dad0->field_4 = 2;

    if (DwcAp_InitConnection(&localBuf) != 0) {
        return;
    }
    Dwc_SetError(9, ~5);
    return;

null_case:
    Dwc_SetError(9, ~3);
}
