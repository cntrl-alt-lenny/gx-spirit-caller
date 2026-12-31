#include "../game/ov002_field.h"
#include "../game/ov002_field_counts.h"

int Ov002_CountMonstersByFace(int player, int faceUp) {
    int i;
    int count = 0;

    for (i = 0; i < MONSTER_SLOTS; i++) {
        if (SLOT(player, i).card.id) {
            if (faceUp == SLOT(player, i).faceUp) {
                count++;
            }
        }
    }
    return count;
}
