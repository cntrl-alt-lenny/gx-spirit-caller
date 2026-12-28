#include "game/types.h"

extern u32 gSave_PlayerTitleBits[];         /* gSave.titles */

int PlayerTitle_IsUnlocked(int title) {
    return gSave_PlayerTitleBits[title / 32] & (1 << (title % 32));
}
