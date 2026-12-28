#include "../game/ov002_chain.h"

extern int Ov002_IsTrapMonster(int player, int slot);
extern unsigned int Card_GetType(int id);

/* Face-up Trap cards in the monster zones (as Trap Monsters) and the back row. */
int Ov002_CountFaceUpTraps(int player) {
    int slot;
    int count = 0;

    for (slot = 0; slot < FIELD_SLOT; slot++) {
        if (SLOT(player, slot).card.id != 0 && SLOT(player, slot).faceUp != 0) {
            if (slot < MONSTER_SLOTS) {
                if (Ov002_IsTrapMonster(player, slot) == 0) {
                    continue;
                }
            }
            if (Card_GetType(SLOT(player, slot).card.id) == CARD_TYPE_TRAP) {
                count++;
            }
        }
    }
    return count;
}
