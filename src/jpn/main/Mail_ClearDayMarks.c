#include "../game/scene2d.h"

extern SavedMail data_02106730[];      /* gSave.mail */

void Mail_ClearDayMarks(void) {
    SavedMail *message = data_02106730;
    int i = 0;

    do {
        if (message->id) {
            message->flags &= ~1;
        }
        i++;
        message++;
    } while (i < SAVED_MAIL_COUNT);
}
