#include "../game/ov002_duel.h"

int Ov002_CountMonstersByPosition(u32 side, u32 id) {
    int count = 0;
    int i;
    Ov002Player *s = data_ov002_022cf08c.players;
    s += side & 1;
    for (i = 0; i < 5; i++) {
        if (s->slots[i].card.id != 0) {
            if (id == s->slots[i].value) {
                count++;
            }
        }
    }
    return count;
}
