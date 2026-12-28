#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern void *Ov002_GetCardWord(int player, int area, int index);
extern void Ov002_QueueDestroyCardOutsideField(int player, int area, int unused,
        const Ov002CardWord *card, int opposing);

/* Queues the destruction of a card in the Extra Deck of player. */
void Ov002_DestroyExtraDeckCard(int player, int index, int opposing) {
    Ov002_QueueDestroyCardOutsideField(player, EXTRA_DECK, index,
            Ov002_GetCardWord(player, EXTRA_DECK, index), opposing);
}
