#include "../game/ov002_field.h"
#include "../game/card_text.h"
#include "../game/ov002_card_search.h"

int Ov002_CountMonstersInGrave(int player) {
    u32 i = 0;
    int count = 0;

    for (; i < DUEL.players[player & 1].graveCount; i++) {
        if (Card_IsMonster(DUEL.players[player & 1].grave[i].id) != 0) {
            count++;
        }
    }
    return count;
}
