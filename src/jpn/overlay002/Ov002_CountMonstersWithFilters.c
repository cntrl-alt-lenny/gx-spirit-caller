#include "../game/ov002_duel.h"

int Ov002_CountMonstersWithFilters(int side, int x, int y)
{
    Ov002Player *s = data_ov002_022cf08c.players;
    int count = 0;
    int i;
    s += side & 1;
    for (i = 0; i < 5; i++) {
        if (s->slots[i].card.id != 0) {
            int a = 0;
            int b = 0;
            if (x == 0 || s->slots[i].active != 0) {
                a = 1;
            }
            if (y == 0 || s->slots[i].value == 0) {
                b = 1;
            }
            if (a != 0 && b != 0) {
                count++;
            }
        }
    }
    return count;
}
