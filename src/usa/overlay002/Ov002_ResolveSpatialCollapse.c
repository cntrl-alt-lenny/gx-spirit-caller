#include "../game/ov002_chain.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_request.h"
#include "../game/ov002_target_slot.h"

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
