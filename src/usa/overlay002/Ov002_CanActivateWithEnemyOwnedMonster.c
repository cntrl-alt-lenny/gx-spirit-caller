#include "../game/ov002_effects.h"
#include "../game/ov002_effect.h"

int Ov002_CanActivateWithEnemyOwnedMonster(Ov002Effect *effect) {
    int player = effect->player;
    int i = 0;
    char *row = ROW_BYTES(player);
    Ov002Slot *slot = &CURSOR_SLOT(row);

    for (; i <= LAST_MONSTER_SLOT; slot++, i++) {
        if (slot->card.id) {
            char *cursor = (char *)((u32)row + SLOT_OFFSET(i));

            if (CURSOR_SLOT(cursor).faceUp && player != CURSOR_SLOT(cursor).card.player) {
                return 1;
            }
        }
    }
    return 0;
}

