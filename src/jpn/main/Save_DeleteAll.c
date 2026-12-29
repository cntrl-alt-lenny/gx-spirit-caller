#include "../game/wifi_link.h"
#include "../game/save_io.h"

int Save_DeleteAll(void) {
    Save_ResetData();
    /* Reset the user data before erasing the backup. */
    Wifi_EnsureUserData();
    if (Save_Exists()) {
        int i;

        Save_EraseBlocks();
        Save_EraseFriends();
        for (i = 0; i < SAVE_RECIPES; i++) {
            Save_EraseRecipe(i);
        }
    }
    SAVE_STATE.slot = -1;
    return 1;
}
