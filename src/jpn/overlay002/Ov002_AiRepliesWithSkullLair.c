#include "../game/ov002_ai.h"
#include "../game/ov002_effects.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_slot_stats.h"

/* Reply when the opponent has a face-up monster whose level the monsters in the own Grave can
 * pay for. */
int Ov002_AiRepliesWithSkullLair(Ov002Effect *effect) {
    int graveMonsters;
    int slotIndex;

    graveMonsters = Ov002_CountMonstersInGrave(effect->player);
    if (graveMonsters != 0) {
        for (slotIndex = 0; slotIndex < MONSTER_SLOTS; slotIndex++) {
            int opponent = 1 - effect->player;
            int id = SLOT(opponent, slotIndex).card.id;
            u16 faceUp = SLOT(opponent, slotIndex).faceUp;
            int level;
            if (faceUp == 0 || id == 0) {
                continue;
            }
            level = Ov002_GetSlotLevel(opponent, slotIndex);
            if (level != 0 && level <= graveMonsters) {
                return 1;
            }
        }
    }
    return 0;
}
