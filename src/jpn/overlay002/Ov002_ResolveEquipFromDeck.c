#include "../game/ov002_chain_state.h"
#include "game/ov002_choice_ids.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_effects.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_request.h"
#include "../game/ov002_slot_stats.h"

typedef unsigned char u8;
int Ov002_ResolveEquipFromDeck(Ov002Effect *self) {
    int pair = Ov002_GetTargetSlot(self, 0);
    switch (gOv002_Chain.resolveResult) {
    case 128:
        if (!Ov002_HasSpellZoneForCard(self->player, 0x13ea) ||
            !Ov002_IsTargetStillThere(self, 0, 0) ||
            !Ov002_MeetsEquipRules(self, (u8)pair, (u8)((u16)pair >> 8))) {
            if (Ov002_CountInDeck(self->player, 0x13ea)) {
                Ov002_SendDeckCardsToGraveOrRemoveByName(self->player, 0x13ea, 0, 0);
                return 1;
            } else {
                Ov002_ShowPrompt(self->player, MSG_NO_DECK_TARGET);
                return 120;
            }
        } else {
            return 127;
        }
    case 127: {
        int slot = Ov002_FindFreeSpellZone(self->player);
        gOv002_Chain.resolveValue = slot;
        Ov002_PlaceDeckCardByName(self->player, 0x13ea, slot);
        return 126;
    }
    case 126:
        Ov002_QueueEquipLink(self->player,
                             (u16)((u8)self->player | ((u8)gOv002_Chain.resolveValue << 8)),
                             (u16)pair);
        return 125;
    case 125:
        Ov002_UpdateDisabledSlotEffects();
        return 1;
    case 120:
        Ov002_RequestShowOtherDeck(1 - self->player);
        return 1;
    case 1:
        Ov002_QueueDeckShuffle(self->player);
        return 0;
    default:
        return 0;
    }
}
