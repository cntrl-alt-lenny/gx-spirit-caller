#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"

enum { MIRAGE_OF_NIGHTMARE = 0x1539 };

extern int Ov002_IsCardActiveAt(int player, int slot, int cardId);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);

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
