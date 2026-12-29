#include "game/ov002_ai_cards.h"
#include "../game/ov002_tables.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_events.h"
#include "../game/ov002_slot_stats.h"

int Ov002_StandbyMirageOfNightmare(int player) {
    while (DUEL.scanIndex < 2 * MONSTER_SLOTS) {
        int side = player ^ (DUEL.scanIndex / MONSTER_SLOTS);
        unsigned slot = DUEL.scanIndex % MONSTER_SLOTS + FIRST_BACK_ROW;
        if (Ov002_IsCardActiveAt(side, slot, MIRAGE_OF_NIGHTMARE)) {
            Ov002CardWord *card = &SLOT(side, slot).card;
            unsigned packed = ((unsigned)(side << 31) & 0x80000000) | TRIGGER_BITS(EVENT_STANDBY) |
                              ((slot << 16) & 0x1f0000) | (u16)Ov002_GetSlotCardId(side, slot);
            Ov002_TryTriggerEffect(packed, (u16)(COPY_AT(card)), 0);
            DUEL.scanIndex++;
            return 0;
        }
        DUEL.scanIndex++;
    }
    return 1;
}
