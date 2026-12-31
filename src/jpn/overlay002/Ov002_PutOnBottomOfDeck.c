#include "../game/ov002_player_fields.h"
#include "../game/ov002_duel.h"

void Ov002_PutOnBottomOfDeck(int player, const Ov002CardWord *card) {
    int side = player & 1;

    Ov002_CopyCardWord(&gOv002_Duel.players[side].deck[gOv002_Duel_DeckCount[side].value], card);
    gOv002_Duel_DeckCount[side].value++;
}
