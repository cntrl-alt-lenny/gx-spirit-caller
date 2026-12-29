#include "../game/deck.h"
#include "../game/duelist.h"
#include "../game/system_work.h"

/* Keep the scale and offset before dividing by 40 to match the original. */
int Duelist_GetStars(int duelist) {
    int level;

    GetSystemWork();
    level = Deck_GetLevel(Duelist_ChooseDeck(duelist, 0));
    return (level * 4 + 20) / 40 + 1;
}
