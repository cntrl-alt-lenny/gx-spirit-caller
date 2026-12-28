#include "../game/ov002_chain.h"

extern int Ov002_CountFieldCardsIncludingBattle(int player);
extern int Ov002_CountSlotsWhere(Ov002Effect *effect, Ov002SlotTest test);
extern void Ov002_RequestCardPrompt(int player, int effectId);
extern void Ov002_RequestChooseEffectTarget(int player, int effectId, int value);
extern int Ov002_FindInHand(int player, u32 copy);
extern void Ov002_SendHandCardToGrave(int player, void *card, int flags);
extern int Ov002_SendSlotToGrave(Ov002Effect *effect, int player, int slot);
extern int Ov002_FitsSlotOtherOwnAffectedCard(Ov002Effect *effect, int player, int slot);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);

int Ov002_ResolveBubbleCrash(Ov002Effect *effect) {
    int state = EFFECTS.resolveResult;
    int player = EFFECTS.targetIndex;

    switch (state) {
    case 0x80:
        EFFECTS.targetIndex = DUEL.turnPlayer;
        Ov002_BeginEventGroup();
        return 0x7f;
    case 0x7f: {
        u32 hand = DUEL.players[player & 1].handCount;
        u32 total = hand + Ov002_CountFieldCardsIncludingBattle(player);
        if (total <= 5) {
            return 0x78;
        }
        if (hand == 0) {
            if (Ov002_CountSlotsWhere(effect,
                    (Ov002SlotTest)Ov002_FitsSlotOtherOwnAffectedCard) == 0) {
                return 0x78;
            }
        }
        Ov002_RequestCardPrompt(player, effect->id);
        return 0x7e;
    }
    case 0x7e: {
        u32 hand = DUEL.players[player & 1].handCount;
        u32 total = hand + Ov002_CountFieldCardsIncludingBattle(player);
        if (total <= 5) {
            return 0x78;
        }
        if (hand == 0) {
            if (Ov002_CountSlotsWhere(effect,
                    (Ov002SlotTest)Ov002_FitsSlotOtherOwnAffectedCard) == 0) {
                return 0x78;
            }
        }
        Ov002_RequestChooseEffectTarget(player, effect->id,
                (u16)((u8)effect->player | ((u8)effect->slot << 8)));
        return 0x7d;
    }
    case 0x7d: {
        int index = Ov002_FindInHand(player, DUEL.replyValues[1]);
        if (index >= 0) {
            Ov002_SendHandCardToGrave(player, &DUEL.players[player & 1].hand[index], 0);
        } else {
            int slot = (DUEL.replyValues[0] >> 8) & 0xff;
            Ov002_SendSlotToGrave(effect, player, slot);
        }
        return 0x7e;
    }
    case 0x78:
        if (player == DUEL.turnPlayer) {
            EFFECTS.targetIndex = player ^ 1;
            return 0x7f;
        }
        Ov002_EndEventGroup();
        return 0;
    }
    return 0;
}
