#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"

enum { GRAVEROBBER_S_RETRIBUTION = 0x1491 };

extern int Ov002_IsCardActiveAt(int player, int slot, int cardId);
extern int Ov002_CountRemovedMonstersExceptValue80(int player);
extern void Ov002_QueueCardActivation(int player, int area, int copy);
extern int Ov002_QueueLoseLifePointsByEffect(int side, int amount, int check, int card);

int Ov002_StandbyGraverobbersRetribution(int player) {
    u32 slot;
    int opponent;

    if (DUEL.scanIndex == 0) {
        DUEL.scanIndex = FIRST_BACK_ROW;
    }

    slot = DUEL.scanIndex;
    if (slot < FIELD_SLOT) {
        opponent = 1 - player;
        do {
            if (Ov002_IsCardActiveAt(player, slot, GRAVEROBBER_S_RETRIBUTION) != 0) {
                int removedMonsters = Ov002_CountRemovedMonstersExceptValue80(opponent);
                if (removedMonsters != 0) {
                    Ov002CardWord *card = &SLOT(player, slot).card;
                    Ov002_QueueCardActivation(player, slot, COPY_AT(card));
                    Ov002_QueueLoseLifePointsByEffect(
                            opponent, removedMonsters * 100, 1, GRAVEROBBER_S_RETRIBUTION);
                    slot = DUEL.scanIndex;
                    DUEL.scanIndex = slot + 1;
                    return 0;
                }
            }
            slot = DUEL.scanIndex + 1;
            DUEL.scanIndex = slot;
        } while (slot < FIELD_SLOT);
    }
    return 1;
}
