#include "../game/save_words.h"
#include "game/types.h"

extern u32 gSave_PlayerTitleBits[];         /* gSave.titles */

void PlayerTitle_Unlock(int title) {
    int word = title / 32;
    int bit = title % 32;

    if (gSave_PlayerTitleBits[word] & (1 << bit)) {
        return;
    }
    gSave_PlayerTitleBits[word] |= 1 << bit;
    SAVE_STATE.data.newTitle = 1;
}
