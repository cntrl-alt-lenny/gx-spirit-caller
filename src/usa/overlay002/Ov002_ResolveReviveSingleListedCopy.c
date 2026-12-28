#include "../game/ov002_effect.h"
struct Ov002CardWord;
typedef unsigned short u16;


#include "../game/ov002_duel.h"
extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect, Ov002Effect *unusedContext);
extern int Ov002_GetTargetCopy(Ov002Effect *effect, int index);
extern unsigned int Ov002_FindCard(unsigned int copy);
extern int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);
extern void Ov002_StartSpecialSummonAskPosition(int player, struct Ov002CardWord *card, int faceUp, int sourceAndFlags);

/* Ov002_ResolveReviveSingleListedCopy: gate on Ov002_CanActivateSpecialSummonWithFreeZone(self) and self's field6
 * top byte == 1; call Ov002_GetTargetCopy(self, 0), then decode
 * Ov002_FindCard()'s packed return (lo byte, mid byte via
 * (u16)>>8, hi16), requiring mid == 14; Ov002_CanSpecialSummonFromGrave gates a
 * final Ov002_StartSpecialSummonAskPosition dispatch into the per-player cf08c table. */
int Ov002_ResolveReviveSingleListedCopy(Ov002Effect *self, Ov002Effect *arg1) {
    if (Ov002_CanActivateSpecialSummonWithFreeZone(self, arg1) == 0)
        return 0;

    if (self->unk7 != 1)
        goto tail;

    {
        int ret = Ov002_FindCard(Ov002_GetTargetCopy(self, 0));
        int lo = ret & 0xff;
        int mid = ((u16)ret >> 8) & 0xff;
        int hi16 = (u16)((unsigned int)ret >> 16);

        if (mid != 14)
            goto tail;

        if (Ov002_CanSpecialSummonFromGrave(self->player, lo, hi16) == 0)
            goto tail;

        {
            Ov002CardWord *addr = &gOv002_Duel.players[lo & 1].grave[hi16];
            Ov002_StartSpecialSummonAskPosition(self->player, addr, 1, self->id << 16);
        }
    }

tail:
    return 0;
}
