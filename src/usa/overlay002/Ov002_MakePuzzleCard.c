#include "../game/ov002_list.h"

Ov002CardWord Ov002_MakePuzzleCard(int player, int id) {
    union {
        Ov002CardWord card;
        int raw;
    } entry = {0};
    int index = DUEL.players[player & 1].nextIndex++;
    entry.card.player = player;
    entry.card.id = id;
    entry.card.index = index;
    DUEL.records[COPY(entry.card)].id = id;
    return entry.card;
}
