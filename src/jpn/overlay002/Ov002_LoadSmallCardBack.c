#include "../game/ov002_board.h"

int Ov002_LoadSmallCardBack(Ov002SmallCardCache *cache, const void *unused1, int unused2, int unused3) {
    return Ov002_LoadSmallCardTiles(cache, 0, 0);
}
