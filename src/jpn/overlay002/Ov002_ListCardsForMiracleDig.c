#include "../game/ov002_effect_choices.h"

extern int Card_IsMonster(int id);
extern int Ov002_IsCardVisible(int player, int area, int index);

/* List the player's removed monsters that are visible. */
void Ov002_ListCardsForMiracleDig(int player, int unusedCard, int unusedFilter) {
    int side = player & 1;
    u32 removedIndex;
    Ov002CardWord *card;

    removedIndex = 0;
    if (DUEL.players[side].removedCount <= removedIndex) {
        return;
    }
    card = DUEL.players[side].removed;
    do {
        if (Card_IsMonster(card->id) != 0 &&
                Ov002_IsCardVisible(player, REMOVED, removedIndex) != 0) {
            Ov002_AddToCardList(player, REMOVED, removedIndex);
        }
        removedIndex++;
        card++;
    } while (removedIndex < DUEL.players[side].removedCount);
}
