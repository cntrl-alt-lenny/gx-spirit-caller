#include <nitro/mi.h>
#include "../game/save_io.h"

int Tutorial_UpdateShown(void) {
    u32 shown[8];
    u32 read[8];
    Save *save = &gSave;
    int changed = 0;
    int i;

    CardData_Load(SAVE_STATE.data.language);
    Tutorial_ListShown(shown, read);
    for (i = 0; i < 8; i++) {
        if ((shown[i] ^ save->tutorialShown[i]) != 0) {
            changed = 1;
            break;
        }
    }
    Copy32(shown, save->tutorialShown, sizeof(shown));
    Copy32(read, save->tutorialRead, sizeof(read));
    CardData_Free();
    return changed;
}
