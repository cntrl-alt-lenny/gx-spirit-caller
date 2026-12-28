#include "../game/scene2d.h"

extern u32 gMailInitialOpenMask[4];           /* initial set of mail IDs */

void Mail_ResetOpen(void) {
    Save *save = &gSave;
    int i;

    for (i = 0; i < 4; i++) {
        save->openMail[i] = gMailInitialOpenMask[i];
    }
}
