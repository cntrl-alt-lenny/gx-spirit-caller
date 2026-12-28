#include "../game/ov002_effect.h"
#include "../game/ov002_duel.h"

extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect, Ov002Effect *unusedContext);
extern unsigned int Ov002_FindCard(unsigned int copy);
extern int Card_IsMonster(int id);
extern int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);
extern int Ov002_StartOptionalActivation(Ov002Effect *effect, Ov002Effect *previous);
extern int Ov002_StartMarkOncePerTurn(Ov002Effect *effect, Ov002Effect *unusedPrevious);

int Ov002_StartOptionalGraveSummonAndMarkUse(Ov002Effect *self, Ov002Effect *arg1) {
    unsigned int v;
    unsigned char lo;
    unsigned short hi;
    unsigned short a;
    int r;

    if (Ov002_CanActivateSpecialSummonWithFreeZone(self, arg1) == 0) return -1;
    v = Ov002_FindCard(self->eventCopy);
    a = v;
    lo = v;
    hi = v >> 16;
    if (((a >> 8) & 0xff) == 0xe) {
        if (Card_IsMonster(gOv002_Duel.records[self->eventCopy].id) != 0) {
            if (Ov002_CanSpecialSummonFromGrave(self->player, lo, hi) != 0) {
                r = Ov002_StartOptionalActivation(self, arg1);
                if (r == 1) Ov002_StartMarkOncePerTurn(self, arg1);
                return r;
            }
        }
    }
    return -1;
}
