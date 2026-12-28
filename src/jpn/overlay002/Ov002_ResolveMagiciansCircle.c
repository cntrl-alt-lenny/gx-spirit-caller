#include "../game/ov002_summon.h"
#include "../game/ov002_chain.h"

extern void *Ov002_GetCardWordByCopy(int copy);
extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_CanSpecialSummon(int player);
extern void Ov002_QueueDeckShuffle(int player);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_ListCards(int player, int card, int filter);
extern void Ov002_RequestShowOtherDeck(int player);
extern void Ov002_RequestCardListChoice(int player, int effectId, int value);
extern void Ov002_StartSpecialSummon(int player, Ov002CardWord *card, int faceUp,
        int position, u32 sourceAndFlags);

int Ov002_ResolveMagiciansCircle(Ov002Effect *self) {
    int side = gOv002_Duel.turnPlayer ^ EFFECTS.targetIndex;
    switch (EFFECTS.resolveResult) {
    case 0x80:
        EFFECTS.targetIndex = 0;
        self->targets[0] = 0;
        self->targets[1] = 0;
        return 0x7f;
    case 0x7f:
        if (Ov002_CanSpecialSummon(side) == 0) {
            return 0x78;
        }
        if (Ov002_CountFreeMonsterZones(side) == 0) {
            return 0x78;
        }
        if (Ov002_ListCards(side, self->id, 0) == 0) {
            return 0x79;
        }
        Ov002_RequestCardListChoice(side, self->id, 0);
        return 0x7e;
    case 0x7e:
        self->targets[side] = gOv002_Duel.replyValues[1];
        return 0x78;
    case 0x79:
        Ov002_RequestShowOtherDeck(1 - side);
        return 0x78;
    case 0x78:
        if (++EFFECTS.targetIndex < 2) {
            return 0x7f;
        }
        EFFECTS.targetIndex = 0;
        Ov002_BeginEventGroup();
        return 0x77;
    case 0x77:
        if (self->targets[side] != 0) {
            Ov002CardWord *record = Ov002_GetCardWordByCopy(self->targets[side]);
            Ov002_StartSpecialSummon(side, record, 1, SUMMON_ATTACK, (unsigned int)self->id << 16);
        }
        if (++EFFECTS.targetIndex < 2) {
            return 0x77;
        }
        return 0x6e;
    case 0x6e:
        Ov002_QueueDeckShuffle(gOv002_Duel.turnPlayer);
        Ov002_QueueDeckShuffle(1 - gOv002_Duel.turnPlayer);
        Ov002_EndEventGroup();
        return 0;
    }
    return 0;
}
