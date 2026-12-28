#include "../game/deck.h"

void Duel_SetDeck(int player, const NamedDeck *source) {
    gSharedState_DeckLanguages[player] = source->language;
    strcpy(gSharedState_DeckNames[player], source->name);
    func_02094688(&source->deck, &gDuelDecks[player], sizeof(DeckCards));
}
