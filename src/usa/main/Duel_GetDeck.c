#include "../game/deck.h"

void Duel_GetDeck(int player, NamedDeck *destination) {
    destination->language = data_02104bce[player];
    strcpy(destination->name, data_02104bd0[player]);
    func_02094688(&data_02104c18[player], &destination->deck, sizeof(DeckCards));
}
