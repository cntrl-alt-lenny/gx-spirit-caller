#include "../game/ov002_board.h"

extern int Ov002_LoadSmallCardTiles(Ov002SmallCardCache *cache, int tileSlot, int cardId);

/* Tile slot zero holds the back. Reuse the oldest picture if the cache is full. */
int Ov002_AcquireSmallCardTiles(Ov002SmallCardCache *cache, int cardId) {
    int oldest = 0;
    int i;
    int slot;

    if (cardId == 0) {
        return SMALL_CARD_BACK;
    }
    for (i = 0; i < SMALL_CARD_SLOTS; i++) {
        if (cardId == cache->cardIds[i]) {
            cache->ages[i] = 0;
            return ((i + 1) << 10) + SMALL_CARD_BACK;
        }
    }
    for (slot = 0; slot < SMALL_CARD_SLOTS; slot++) {
        if (cache->cardIds[slot] == 0) {
            break;
        }
        if (cache->ages[slot] > cache->ages[oldest]) {
            oldest = slot;
        }
    }
    if (slot == SMALL_CARD_SLOTS) {
        slot = oldest;
    }
    cache->cardIds[slot] = cardId;
    cache->ages[slot] = 0;
    return Ov002_LoadSmallCardTiles(cache, slot + 1, cardId);
}
