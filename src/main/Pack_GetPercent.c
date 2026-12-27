#include "game/scene2d.h"

extern unsigned char data_021064d0[]; /* gSave.packs[0].percent */

unsigned char Pack_GetPercent(int pack) {
    return data_021064d0[(pack - 1) * sizeof(SavedPack)];
}
