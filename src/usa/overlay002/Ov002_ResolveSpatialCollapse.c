#include "../game/ov002_chain.h"

extern int Ov002_CountFieldCardsIncludingBattle(int player);
extern int Ov002_CountSlotsWhere(Ov002Effect *effect, Ov002SlotTest test);
extern void Ov002_RequestCardPrompt(int player, int effectId);
extern void Ov002_RequestChooseEffectTarget(int player, int effectId, int value);
extern int Ov002_SendSlotToGrave(Ov002Effect *effect, int player, int slot);
extern int Ov002_FitsSlotOtherOwnAffectedCard(Ov002Effect *effect, int player, int slot);

/* targetIndex keeps the player who sends cards. */
int Ov002_ResolveSpatialCollapse(Ov002Effect *effect) {
    int state = EFFECTS.resolveResult;
    int player = EFFECTS.targetIndex;

    switch (state) {
    case 0x80:
        EFFECTS.targetIndex = DUEL.turnPlayer;
        return 0x7f;
    case 0x7f: {
        int count = Ov002_CountFieldCardsIncludingBattle(player);
        if (count <= 5) {
            return 0x78;
        }
        count = Ov002_CountSlotsWhere(effect, (Ov002SlotTest)Ov002_FitsSlotOtherOwnAffectedCard);
        if (count == 0) {
            return 0x78;
        }
        Ov002_RequestCardPrompt(player, effect->id);
        return 0x7e;
    }
    case 0x7e: {
        int count = Ov002_CountFieldCardsIncludingBattle(player);
        if (count <= 5) {
            return 0x78;
        }
        count = Ov002_CountSlotsWhere(effect, (Ov002SlotTest)Ov002_FitsSlotOtherOwnAffectedCard);
        if (count == 0) {
            return 0x78;
        }
        Ov002_RequestChooseEffectTarget(player, effect->id,
                (u16)((u8)effect->player | ((u8)effect->slot << 8)));
        return 0x7d;
    }
    case 0x7d: {
        u16 target = DUEL.replyValues[0];
        Ov002_SendSlotToGrave(effect, player, (target >> 8) & 0xff);
        return 0x7e;
    }
    case 0x78:
        if (player != DUEL.turnPlayer) {
            return 0;
        }
        EFFECTS.targetIndex = player ^ 1;
        return 0x7f;
    default:
        return 0;
    }
}
