#include "game/deck.h"

void Duel_SetDeck(int player, const NamedDeck *source) {
    data_02104cae[player] = source->language;
    strcpy(data_02104cb0[player], source->name);
    func_02094688(&source->deck, &data_02104cf8[player], sizeof(DeckCards));
}
