#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"

extern int Ov002_DestroySlotByCardId(int arg0, int arg1, int arg2, int arg3);

int Ov002_EndPhaseCard5640(u32 turnPlayer) {
    while (DUEL.scanIndex < 2 * MONSTER_SLOTS) {
        u32 i = DUEL.scanIndex;
        u32 side = turnPlayer ^ (i / MONSTER_SLOTS);
        if (SLOT(side, i % MONSTER_SLOTS).card.id == 0x1608) {
            Ov002_DestroySlotByCardId(side, i % MONSTER_SLOTS, 0, 0);
            DUEL.scanIndex++;
            return 0;
        }
        DUEL.scanIndex++;
    }
    return 1;
}
