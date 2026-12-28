#include "../game/ov002_effect_steps.h"

extern int Ov002_IsNormalMonsterInSlot(int player, int slot);
extern int Ov002_SlotMatchesCardId(int player, int slot, int cardId);
extern int Card_IsToken(int id);

/* One of the player's face-up Normal Monsters, not a token, if exactly three with its name are
 * face up there. */
int Ov002_FitsSlotDeltaAttacker(Ov002Effect *effect, int player, int slot) {
    int id = SLOT(player, slot).card.id;
    int currentId = Ov002_GetSlotCardId(player, slot);
    int i;
    int count;

    if (id == 0) {
        return 0;
    }
    if (player != effect->player) {
        return 0;
    }
    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    if (SLOT(player, slot).faceUp == 0) {
        return 0;
    }
    if (Ov002_IsNormalMonsterInSlot(player, slot) == 0) {
        return 0;
    }
    if (Card_IsToken(id) != 0) {
        return 0;
    }
    count = 0;
    for (i = 0; i <= LAST_MONSTER_SLOT; i++) {
        if (SLOT(player, i).faceUp != 0) {
            if (Ov002_SlotMatchesCardId(player, i, currentId) != 0) {
                count++;
            }
        }
    }
    return count == 3;
}
