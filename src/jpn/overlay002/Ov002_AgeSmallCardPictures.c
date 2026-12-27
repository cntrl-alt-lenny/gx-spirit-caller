#include "../game/ov002_board.h"

void Ov002_AgeSmallCardPictures(Ov002SmallCardCache *cache) {
    int i;

    for (i = 0; i < SMALL_CARD_SLOTS; i++) {
        if (cache->cardIds[i]) {
            cache->ages[i]++;
        }
    }
}
