#include "../game/save_io.h"

extern int Wifi_EnsureUserData(void);        /* reset before erasing the backup */
extern int Save_EraseBlocks(void);
extern int Save_EraseFriends(void);
extern int Save_EraseRecipe(int slot);

int Save_DeleteAll(void) {
    Save_ResetData();
    Wifi_EnsureUserData();
    if (Save_Exists()) {
        int i;

        Save_EraseBlocks();
        Save_EraseFriends();
        for (i = 0; i < SAVE_RECIPES; i++) {
            Save_EraseRecipe(i);
        }
    }
    gSaveState.slot = -1;
    return 1;
}
