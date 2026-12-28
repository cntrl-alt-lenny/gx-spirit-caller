#include "../game/scene2d.h"

extern unsigned char gSave_PackPercent[]; /* gSave.packs[0].percent */

unsigned char Pack_GetPercent(int pack) {
    return gSave_PackPercent[(pack - 1) * sizeof(SavedPack)];
}
