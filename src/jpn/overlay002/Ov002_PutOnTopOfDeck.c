#include "../game/ov002_duel.h"

extern void Ov002_CopyCardWord(Ov002CardWord *dst, const Ov002CardWord *src);

void Ov002_PutOnTopOfDeck(int player, const Ov002CardWord *card) {
    int i;

    player &= 1;
    for (i = gOv002_Duel.players[player].deckCount; i > 0; i--) {
        Ov002_CopyCardWord(&gOv002_Duel.players[player].deck[i],
                &gOv002_Duel.players[player].deck[i - 1]);
    }
    gOv002_Duel.players[player].deckCount++;
    Ov002_CopyCardWord(gOv002_Duel.players[player].deck, card);
}
