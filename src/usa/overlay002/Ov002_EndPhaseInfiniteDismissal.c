#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_display_commands.h"
#include "../game/ov002_end_phase.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_slot_stats.h"

enum { INFINITE_DISMISSAL = 0x13f8 };

int Ov002_EndPhaseInfiniteDismissal(int turnPlayer) {
    int side, slot, slotMask;
    if (DUEL.scanIndex != 0) {
        return 1;
    }
    if (Ov002_CountActiveCards(INFINITE_DISMISSAL) != 0) {
        slotMask = 0;
        for (side = 0; side < 2; side++) {
            for (slot = 0; slot < MONSTER_SLOTS; slot++) {
                if (SLOT(side, slot).card.id != 0 && SLOT(side, slot).faceUp != 0 &&
                        Ov002_GetSlotLevel(side, slot) <= 3 &&
                        (SLOT(side, slot).flags >> 16 & 1 || SLOT(side, slot).flags >> 17 & 1)) {
                    slotMask |= 1 << (slot + side * 16);
                }
            }
        }
        if (slotMask != 0) {
            int sourcePlayer = 1 - turnPlayer;
            if (Ov002_CountActiveCardsOf(sourcePlayer, INFINITE_DISMISSAL, -1) == 0) {
                sourcePlayer = turnPlayer;
            }
            Ov002_QueueShowActiveCardEffects(-1, INFINITE_DISMISSAL);
            Ov002_DestroySlotsBySourceCardId(sourcePlayer, INFINITE_DISMISSAL, slotMask);
            DUEL.scanIndex++;
            return 0;
        }
    }
    return 1;
}
