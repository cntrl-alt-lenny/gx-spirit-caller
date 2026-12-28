#include "../game/ov002_chain.h"

extern int Ov002_FitsSlotOwnTokenOrSendableMonster(Ov002Effect *effect, int player, int slot);
extern int Ov002_FitsSlotOwnFaceUpMonsterTarget(Ov002Effect *effect, int player, int slot);

/* targets[1] holds the id of the monster sent as the cost. Before it is sent, a monster fits if
 * another one is left to target; afterwards this tests the target. */
int Ov002_FitsSlotGiftOfTheMartyr(Ov002Effect *effect, int player, int slot) {
    int i;
    if (effect->targets[1] != 0) {
        return Ov002_FitsSlotOwnFaceUpMonsterTarget(effect, player, slot);
    }
    if (Ov002_FitsSlotOwnTokenOrSendableMonster(effect, player, slot) != 0) {
        for (i = 0; i <= LAST_MONSTER_SLOT; i++) {
            if (slot == i) {
                continue;
            }
            if (Ov002_FitsSlotOwnFaceUpMonsterTarget(effect, player, i) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
