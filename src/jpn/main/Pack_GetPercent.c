#include "../game/deck.h"
#include "../game/scene2d.h"

unsigned char Pack_GetPercent(int pack) {
    return gSave.packs[pack - 1].percent;
}
