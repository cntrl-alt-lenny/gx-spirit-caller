#include "../game/ov002_ai.h"
#include "../game/ov002_effects.h"

extern int Ov002_CountMonstersInGrave(int player);
extern int Ov002_GetSlotLevel(int player, int slot);

/* Reply when the opponent has a face-up monster whose level the monsters in the own Grave can
 * pay for. */
int Ov002_AiRepliesWithSkullLair(Ov002Effect *effect) {
    int graveMonsters;
    int slotIndex;

    graveMonsters = Ov002_CountMonstersInGrave(effect->player);
    if (graveMonsters == 0) {
        goto none;
    }
    for (slotIndex = 0; slotIndex < MONSTER_SLOTS; slotIndex++) {
        int opponent = 1 - effect->player;
        char *row = ROW_BYTES(opponent) + SLOT_OFFSET(slotIndex);
        int id = CURSOR_SLOT(row).card.id;
        u16 faceUp = CURSOR_SLOT(row).faceUp;
        int level;
        if (faceUp == 0 || id == 0) {
            continue;
        }
        level = Ov002_GetSlotLevel(opponent, slotIndex);
        if (level == 0) {
            continue;
        }
        if (level <= graveMonsters) {
            return 1;
        }
    }
none:
    return 0;
}
