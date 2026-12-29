#include "../game/deck.h"

void Duel_GetDeck(int player, NamedDeck *destination) {
    destination->language = gSharedState_DeckLanguages[player];
    strcpy(destination->name, gSharedState_DeckNames[player]);
    MI_CpuCopyBytes(&gDuelDecks[player], &destination->deck, sizeof(DeckCards));
}
