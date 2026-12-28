#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern void *Ov002_GetCardWord(int player, int area, int index);
extern void Ov002_QueueDestroyCardOutsideField(int player, int area, int unused,
        const Ov002CardWord *card, int opposing);

/* Queues the destruction of a card in the Deck of player. */
void Ov002_DestroyDeckCard(int player, int index, int opposing) {
    Ov002_QueueDestroyCardOutsideField(player, DECK, index, Ov002_GetCardWord(player, DECK, index),
            opposing);
}
