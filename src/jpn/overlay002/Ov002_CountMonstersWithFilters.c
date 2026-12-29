#include "../game/ov002_duel.h"
#include "../game/ov002_field_counts.h"

int Ov002_CountMonstersWithFilters(int side, int faceUpOnly, int attackOnly)
{
    Ov002Player *s = gOv002_Duel.players;
    int count = 0;
    int i;
    s += side & 1;
    for (i = 0; i < 5; i++) {
        if (s->slots[i].card.id != 0) {
            int a = 0;
            int b = 0;
            if (faceUpOnly == 0 || s->slots[i].active != 0) {
                a = 1;
            }
            if (attackOnly == 0 || s->slots[i].value == 0) {
                b = 1;
            }
            if (a != 0 && b != 0) {
                count++;
            }
        }
    }
    return count;
}
