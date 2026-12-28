#include "game/types.h"

/* The full save structure changes the order of the title and notification stores. */
extern struct {
    char pad00[0xa88];
    int newTitle;
} gSaveState;

extern u32 gSave_PlayerTitleBits[];         /* gSave.titles */

void PlayerTitle_Unlock(int title) {
    int word = title / 32;
    int bit = title % 32;

    if (gSave_PlayerTitleBits[word] & (1 << bit)) {
        return;
    }
    gSave_PlayerTitleBits[word] |= 1 << bit;
    gSaveState.newTitle = 1;
}
