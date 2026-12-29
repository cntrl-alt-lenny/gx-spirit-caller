#include "../game/ov002_effects.h"
#include "game/card_ids.h"
#include "../game/ov002_display_commands.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_slot_effects.h"

int Ov002_SendMarkedMonstersToGrave12FB(void) {
    int scan, slot, markedSlots, player, opposing;

    if (Ov002_CountActiveCards(0x12fb) != 0) {
        markedSlots = 0;
        for (scan = 0; scan < 2; scan++) {
            for (slot = 0; slot < MONSTER_SLOTS; slot++) {
                /* This trap tests a slot marker keyed by Monster Reborn. */
                if (Ov002_SlotHasEffect(scan, slot, MONSTER_REBORN) != 0) {
                    if (Ov002_IsUnaffectedByTrap(scan, slot,
                                Ov002_CountActiveCardsOf(1 - scan, 0x12fb, -1) > 0) == 0) {
                        markedSlots |= 1 << (slot + scan * 16);
                    }
                }
            }
        }
        if (markedSlots != 0) {
            Ov002_QueueShowActiveCardEffects(-1, 0x12fb);
            for (scan = 0; scan < 2; scan++) {
                player = DUEL.turnPlayer ^ scan;
                opposing = Ov002_CountActiveCardsOf(1 - player, 0x12fb, -1) > 0;
                for (slot = 0; slot < MONSTER_SLOTS; slot++) {
                    if (markedSlots & (1 << (player * 16 + slot))) {
                        Ov002_SendSlotToGraveBySourceCardId(player, slot, opposing, 0x12fb);
                    }
                }
            }
            return 1;
        }
    }
    return 0;
}
