#include "game/ov002_decision_cards.h"
#include "game/ov002_areas.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_effects.h"
#include "../game/ov002_events.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_selection.h"
#include "../game/ov002_slot_effects.h"

extern int Card_IsFusion(int id);
u32 Ov002_MoveSlotsByEffect(Ov002Effect *effect, u32 mask, int kind, int flags)
{
    int i, side, j;
    u32 selected, excluded;
    int bit;
    u32 saved;
    int base;
    int position;
    Ov002Slot *slot;
    int player, index;
    saved = gOv002_Duel.leavingSlots;
    selected = Ov002_FilterMovableSlots(effect, mask, kind, (flags & 2) != 0);
    excluded = 0;

    if (flags & 2) {
        for (i = 0; i < 2; i++) {
            side = gOv002_Duel.turnPlayer ^ i;
            base = side << 4;
            for (j = 0, bit = base; j <= 4; bit++, j++) {
                if (selected & (1 << bit)) {
                    if (Ov002_CountEnabledSlotLinksById(side, j,
                        HEAVY_MECH_SUPPORT_PLATFORM) != 0) {
                        excluded |= 1 << bit;
                    }
                }
            }
            if (effect->id != 0) {
                for (bit = 5, j = base + 5; bit <= FIELD_SLOT; j++, bit++) {
                    if (selected & (1 << j)) {
                        if (Ov002_SlotHasEffect(side, bit, MAGIC_REFLECTOR) != 0) {
                            excluded |= 1 << j;
                        }
                    }
                }
            }
        }
    }
    for (i = 0; i < 2; i++) {
        j = gOv002_Duel.turnPlayer ^ i;
        for (bit = 0, side = j << 4; bit <= FIELD_SLOT; side++, bit++) {
            if (selected & (1 << side)) {
                Ov002_MarkLeavingSlots(j, bit, flags, effect->id, j != effect->player);
            }
        }
    }
    if (gOv002_Duel.leavingSlots != 0) {
        Ov002_UpdateDisabledSlotEffects();
        gOv002_Duel.removeInstead = Ov002_GetRemoveInsteadMask();
        Ov002_BeginEventGroup();
        gOv002_Duel.leavingSlots = saved | (selected ^ excluded);
        for (i = 0; i < 2; i++) {
            Ov002Player *row;
            player = gOv002_Duel.turnPlayer ^ i;
            row = &gOv002_Duel.players[player & 1];
            position = player << 4;
            slot = row->slots;
            for (index = 0; index <= FIELD_SLOT; position++, slot++, index++) {
                if (selected & (1 << position)) {
                    int code;
                    if (Card_IsFusion(slot->card.id) != 0 && (kind == HAND || kind == DECK)) {
                        code = EXTRA_DECK;
                    } else {
                        code = kind;
                    }
                    gOv002_Duel.leavingSlots &= ~(1 << position);
                    Ov002_QueueSlotDeparture(player, index, code, flags + (player != (effect->player ^ effect->swapPlayer)) + 0x10000, effect->id);
                }
            }
        }
        Ov002_EndEventGroup();
    }
    return gOv002_Duel.leavingSlots ^ saved;
}
