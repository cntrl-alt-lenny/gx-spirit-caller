#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"

extern int Ov002_IsCardActiveAt(int player, int slot, int cardId);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);

int Ov002_StandbyCard5776(int player) {
    u32 i;
    i = DUEL.scanIndex;
    if (i < 2 * MONSTER_SLOTS) {
        do {
            int side = player ^ (i / MONSTER_SLOTS);
            int slot = i % MONSTER_SLOTS;
            if (Ov002_IsCardActiveAt(side, slot, 0x1690) != 0) {
                Ov002CardWord *word = &SLOT(side, slot).card;
                int id = Ov002_GetSlotCardId(side, slot);
                unsigned playerBits = side << 31;
                unsigned slotBits = slot << 16;
                u16 copy = COPY_AT(word);
                unsigned packed;
                playerBits &= 0x80000000;
                playerBits |= TRIGGER_BITS(EVENT_STANDBY);
                slotBits &= 0x1f0000;
                packed = playerBits | slotBits;
                packed |= (u16)id;
                Ov002_TryTriggerEffect(packed, copy, 0);
                i = DUEL.scanIndex;
                DUEL.scanIndex = i + 1;
                return 0;
            }
            i = DUEL.scanIndex + 1;
            DUEL.scanIndex = i;
        } while (i < 2 * MONSTER_SLOTS);
    }
    return 1;
}
