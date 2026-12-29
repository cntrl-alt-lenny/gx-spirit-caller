#include "../game/mail_tables.h"
#include "../game/scene2d.h"


void Mail_ResetOpen(void) {
    Save *save = &gSave;
    int i;

    for (i = 0; i < 4; i++) {
        save->openMail[i] = gMailInitialOpenMask[i];
    }
}
