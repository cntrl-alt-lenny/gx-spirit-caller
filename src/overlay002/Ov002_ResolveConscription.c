#include "game/ov002_areas.h"

/* Ov002_ResolveConscription: opponent (1-self->b0) per-player guard chain.
 * If cf17c[opp*0x868] is 0, bail. Else pull slot id from
 * cf16c[opp*0x868+0x260], run several guard predicates, and dispatch to
 * one of three tail actions depending on which guards pass. Every path
 * shares a single "return 0" epilogue. */
#include "ov002_core.h"

extern int Card_IsMonster(int id);
extern int func_020305d8(int a);
extern int Ov002_CountFreeMonsterZones(int a);
extern int func_ov002_021c988c(int player, int area, int index);
extern int func_ov002_021ca440(int player, int id);
extern int Ov002_QueueMoveCopyDeckToHand(int a, void *rec, int c);
extern void Ov002_QueueShowTargetAtDeckTop(int player);
extern void Ov002_SendDeckTopToGrave(int a, int b, int c);
extern void Ov002_QueueFlipDeckTopDisplay(int player);
extern void Ov002_QueueSetPlayerFlag(int player, int bit, int enabled);
extern void func_ov002_0227adb8(int player, void *card, int faceUp, int sourceAndFlags);

int Ov002_ResolveConscription(struct Ov002Self *self)
{
    unsigned int opp = (1 - self->b0) & 1;

    if (*(int *)((char *)data_ov002_022cf17c + opp * 0x868) == 0) {
        goto end;
    }

    {
        int slotId = ((struct Ov002Slot *)(data_ov002_022cf16c + opp * 0x868 + 0x260))->id;

        if (func_ov002_021c988c(1 - self->b0, DECK, 0) == 0) {
            Ov002_QueueFlipDeckTopDisplay(1 - self->b0);
        }
        Ov002_QueueShowTargetAtDeckTop(1 - self->b0);

        if (Card_IsMonster(slotId) != 0
            && func_020305d8(slotId) != 0
            && func_ov002_021ca440(self->b0, slotId) != 0) {
            if (Ov002_CountFreeMonsterZones(self->b0) != 0
                && ((int (*)(int))Ov002_CanSpecialSummon)(self->b0) != 0) {
                func_ov002_0227adb8(self->b0,
                    data_ov002_022cf16c + (((1 - self->b0) & 1) * 0x868) + 0x260, 1, 0);
                goto end;
            }
            Ov002_SendDeckTopToGrave(1 - self->b0, 1, 1);
            goto end;
        }
        Ov002_QueueMoveCopyDeckToHand(1 - self->b0, (data_ov002_022cf16c + (((1 - self->b0) & 1) * 0x868) + 0x260), 0);
        Ov002_QueueSetPlayerFlag(1 - self->b0, 2, 1);
    }
end:
    return 0;
}
