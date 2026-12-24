#include "../game/ov002_duel.h"

extern void Ov002_CopyCardWord(int *dst, const int *src);
void Ov002_PutOnTopOfDeck(int player, const int *value) {
    int i;
    player &= 1;
    for (i = data_ov002_022cf08c.players[player].deckCount; i > 0; i--) {
        Ov002_CopyCardWord((int *)&data_ov002_022cf08c.players[player].deck[i], (int *)&data_ov002_022cf08c.players[player].deck[i - 1]);
    }
    data_ov002_022cf08c.players[player].deckCount++;
    Ov002_CopyCardWord((int *)data_ov002_022cf08c.players[player].deck, value);
}
