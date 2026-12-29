#include "../game/ov002_duel.h"
#include "../game/ov002_field_counts.h"

int Ov002_CountMonstersByPosition(u32 side, u32 battlePosition) {
    int count = 0;
    int i;
    Ov002Player *s = gOv002_Duel.players;
    s += side & 1;
    for (i = 0; i < 5; i++) {
        if (s->slots[i].card.id != 0) {
            if (battlePosition == s->slots[i].value) {
                count++;
            }
        }
    }
    return count;
}
