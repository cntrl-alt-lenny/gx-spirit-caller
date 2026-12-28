#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"
#include "ov002_core.h"


extern int Card_IsMonster(int id);
extern unsigned int Ov002_FindCard(unsigned int copy);
extern int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp, int sourceAndFlags);

int Ov002_ResolveReviveRecordedMonster(Ov002Effect *self, Ov002Effect *arg1) {
    int callResult;
    unsigned int byte1;
    unsigned int byte0;
    unsigned int high16;

    if (Ov002_CanActivateSpecialSummonWithFreeZone(self, arg1) == 0) {
        return 0;
    }
    callResult = Ov002_FindCard(self->value);
    byte1 = ((unsigned short)callResult >> 8) & 0xff;
    byte0 = callResult & 0xff;
    high16 = (unsigned short)((unsigned int)callResult >> 16);

    if (byte1 == 0xe) {
        if (Card_IsMonster(gOv002_Duel.records[self->value].id) != 0) {
            if (Ov002_CanSpecialSummonFromGrave(self->player, byte0, high16) != 0) {
                Ov002Player *rowBase = &gOv002_Duel.players[byte0 & 1];
                Ov002CardWord *arr = rowBase->grave;
                Ov002_StartSpecialSummonAskPosition(self->player, &arr[high16], 1, (int)self->id << 16);
            }
        }
    }
    return 0;
}
