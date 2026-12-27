#include "../game/deck.h"

void Duel_SetDeck(int player, const NamedDeck *source) {
    data_02104bce[player] = source->language;
    strcpy(data_02104bd0[player], source->name);
    func_02094688(&source->deck, &data_02104c18[player], sizeof(DeckCards));
}
