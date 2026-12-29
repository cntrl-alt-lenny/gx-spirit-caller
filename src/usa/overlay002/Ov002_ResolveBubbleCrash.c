#include "../game/ov002_chain.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_events.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_request.h"
#include "../game/ov002_target_slot.h"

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
