#include "../game/save_words.h"
#include "game/types.h"

void PlayerTitle_Unlock(int title) {
    int word = title / 32;
    int bit = title % 32;

    if (gSave.titles[word] & (1 << bit)) {
        return;
    }
    gSave.titles[word] |= 1 << bit;
    SAVE_STATE.data.newTitle = 1;
}
