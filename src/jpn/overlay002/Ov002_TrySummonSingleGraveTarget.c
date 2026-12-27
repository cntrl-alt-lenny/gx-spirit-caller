#include "ov002_core.h"

struct Self0220e650 {
    unsigned short f0;
    unsigned short b0 : 1;
    unsigned short mid : 13;
    unsigned short b14 : 1;
    unsigned short b15 : 1;
    unsigned short _pad4;
    unsigned short f6_lo : 8;
    unsigned short f6_hi : 8;
};

extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanSpecialSummonExceptSource(int arg0, int arg1);
extern int Ov002_GetTargetCopy(void *effect, int index);
extern int Ov002_FindCard(unsigned int copy);
extern int func_ov002_021c3304(int player, int gravePlayer, int graveIndex);
extern void func_ov002_0227acc8(int player, void *card, int faceUp, int sourceAndFlags);

int Ov002_TrySummonSingleGraveTarget(struct Self0220e650 *self) {
    int xorFlag = self->b0 ^ self->b14;

    if (Ov002_CountFreeMonsterZones(xorFlag) == 0) {
        return 0;
    }
    if (Ov002_CanSpecialSummonExceptSource(self->b0, self->f0) == 0) {
        return 0;
    }
    if (self->f6_hi != 1) {
        goto fail;
    }
    {
        int callResult;
        unsigned int byte1;
        unsigned int byte0;
        unsigned int high16;

        callResult = Ov002_FindCard(Ov002_GetTargetCopy(self, 0));
        byte1 = ((unsigned short)callResult >> 8) & 0xff;
        byte0 = callResult & 0xff;
        high16 = (unsigned short)((unsigned int)callResult >> 16);

        if (byte1 != 0xe) {
            goto fail;
        }
        if (func_ov002_021c3304(xorFlag, byte0, high16) == 0) {
            goto fail;
        }
        {
            char *rowBase = data_ov002_022cf08c + (byte0 & 1) * 0x868;
            int *arr = (int *)(rowBase + 0x418);
            func_ov002_0227acc8(xorFlag, &arr[high16], 1, (int)self->f0 << 16);
        }
    }
    return 1;

fail:
    return 0;
}
