#include "../game/ov002_effect_steps.h"

extern int Card_IsSpirit(int id);

/* A face-up Spirit monster of the opponent. */
int Ov002_FitsSlotCorpseOfYataGarasu(Ov002Effect *effect, int player, int slot) {
    int id;

    if (player == effect->player) {
        return 0;
    }
    if (slot > LAST_MONSTER_SLOT) {
        return 0;
    }
    id = SLOT(player, slot).card.id;
    if (id == 0) {
        return 0;
    }
    if (SLOT(player, slot).faceUp == 0) {
        return 0;
    }
    return Card_IsSpirit(id) != 0;
}
