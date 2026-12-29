#include "../game/deck.h"

void Duel_SetDeck(int player, const NamedDeck *source) {
    gSharedState_DeckLanguages[player] = source->language;
    strcpy(gSharedState_DeckNames[player], source->name);
    MI_CpuCopyBytes(&source->deck, &gDuelDecks[player], sizeof(DeckCards));
}
