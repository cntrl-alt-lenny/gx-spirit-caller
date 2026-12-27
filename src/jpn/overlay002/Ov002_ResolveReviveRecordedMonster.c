#include "../game/ov002_duel.h"
#include "ov002_core.h"

struct Self022286ec {
    unsigned short f0;
    unsigned short b0 : 1;
    unsigned short rest : 15;
    char _pad4[16];
    int f14;
};

extern int Card_IsMonster(int id);
extern int Ov002_FindCard(int copy);
extern int func_ov002_021c3304(int player, int gravePlayer, int graveIndex);
extern void func_ov002_0227acc8(int player, void *card, int faceUp, int sourceAndFlags);

int Ov002_ResolveReviveRecordedMonster(struct Self022286ec *self, int arg1) {
    int callResult;
    unsigned int byte1;
    unsigned int byte0;
    unsigned int high16;

    if (Ov002_CanActivateSpecialSummonWithFreeZone((struct Ov002Self *)self, arg1) == 0) {
        return 0;
    }
    callResult = Ov002_FindCard(self->f14);
    byte1 = ((unsigned short)callResult >> 8) & 0xff;
    byte0 = callResult & 0xff;
    high16 = (unsigned short)((unsigned int)callResult >> 16);

    if (byte1 == 0xe) {
        if (Card_IsMonster(data_ov002_022cf08c.records[self->f14].id) != 0) {
            if (func_ov002_021c3304(self->b0, byte0, high16) != 0) {
                Ov002Player *rowBase = &data_ov002_022cf08c.players[byte0 & 1];
                Ov002CardWord *arr = rowBase->grave;
                func_ov002_0227acc8(self->b0, &arr[high16], 1, (int)self->f0 << 16);
            }
        }
    }
    return 0;
}
