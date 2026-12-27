#include "game/types.h"

extern u32 data_021059b8[];         /* gSave.titles */

int PlayerTitle_IsUnlocked(int title) {
    return data_021059b8[title / 32] & (1 << (title % 32));
}
