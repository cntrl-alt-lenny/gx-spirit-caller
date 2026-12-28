#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"

enum { TWO_MAN_CELL_BATTLE = 0x17f8 };

extern int Ov002_IsCardActiveAt(int player, int slot, int cardId);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);

int Ov002_EndPhaseTwoManCellBattle(u32 turnPlayer) {
    u32 i = DUEL.scanIndex;
    while (i < 2 * MONSTER_SLOTS) {
        int side = turnPlayer ^ (i / MONSTER_SLOTS);
        int slot = i % MONSTER_SLOTS + FIRST_BACK_ROW;
        if (Ov002_IsCardActiveAt(side, slot, TWO_MAN_CELL_BATTLE) != 0) {
            Ov002Slot *entry = &SLOT(side, slot);
            int id = Ov002_GetSlotCardId(side, slot);
            u32 packed = ((side << 31) & 0x80000000) | (EVENT_END_PHASE << 25) |
                         (((side ^ turnPlayer) << 24) & 0x01000000) | 0x200000 |
                         ((slot << 16) & 0x1f0000);
            Ov002_TryTriggerEffect(packed | (u16)id, (u16)(COPY(entry->card)), 0);
            DUEL.scanIndex++;
            return 0;
        }
        i = DUEL.scanIndex + 1;
        DUEL.scanIndex = i;
    }
    return 1;
}
