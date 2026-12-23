/* DWC_CreateExchangeToken: zero b (12B), then either struct-copy a's sub-object
 * into b (fast path) or route b through DWCi_Acc_SetGsProfileId/DWCi_Acc_SetFlag_DataType.
 *
 * DWCi_Acc_IsAuthentic is a tail-call thunk to DWCi_Acc_IsValidLoginId elsewhere (its own
 * file declares it void), but its compiled tail-branch leaves DWCi_Acc_IsValidLoginId's
 * real return value in r0 for this caller to test -- declare it int-
 * returning here to capture that.
 */

#include <nitro/dwc_friend.h>
#include <nitro/mi.h>

struct S12_02052e30 {
    int w0, w1, w2;
};

struct S02052e30 {
    unsigned char pad_00[0x4];
    struct S12_02052e30 sub; /* 0x4 */
    unsigned char pad_10[0x1c - 0x10];
    int field_1c;             /* 0x1c */
};

extern int DWCi_Acc_IsAuthentic(void *p);
extern void DWCi_Acc_SetGsProfileId(void *p, int value);

void DWC_CreateExchangeToken(struct S02052e30 *a, struct S12_02052e30 *b) {
    MI_CpuFill8(b, 0, 0xc);
    if (DWCi_Acc_IsAuthentic(a) == 0) {
        *b = a->sub;
        return;
    }
    DWCi_Acc_SetGsProfileId(b, a->field_1c);
    DWCi_Acc_SetFlag_DataType(b, 3);
}
