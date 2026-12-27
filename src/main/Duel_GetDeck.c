#include "game/deck.h"

void Duel_GetDeck(int player, NamedDeck *destination) {
    destination->language = data_02104cae[player];
    strcpy(destination->name, data_02104cb0[player]);
    func_02094688(&data_02104cf8[player], &destination->deck, sizeof(DeckCards));
}
