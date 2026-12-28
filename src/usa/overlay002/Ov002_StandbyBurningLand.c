#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"

enum { BURNING_LAND = 0x1406 };

extern int Ov002_IsCardActiveAt(int player, int slot, int cardId);
extern void Ov002_QueueCardActivation(int player, int area, int copy);
extern int Ov002_QueueLoseLifePointsByEffect(int side, int amount, int check, int card);

int Ov002_StandbyBurningLand(int player) {
    u32 i;

    i = DUEL.scanIndex;
    if (i < 2 * MONSTER_SLOTS) {
        do {
            int side = player ^ (i / MONSTER_SLOTS);
            int slot = i % MONSTER_SLOTS + FIRST_BACK_ROW;
            if (Ov002_IsCardActiveAt(side, slot, BURNING_LAND) != 0) {
                Ov002CardWord *card = &SLOT(side, slot).card;
                Ov002_QueueCardActivation(side, slot, COPY_AT(card));
                Ov002_QueueLoseLifePointsByEffect(player, 500, player != side, BURNING_LAND);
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
