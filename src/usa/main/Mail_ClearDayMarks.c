#include "../game/scene2d.h"

extern SavedMail gSave_Mail[];      /* gSave.mail */

void Mail_ClearDayMarks(void) {
    SavedMail *message = gSave_Mail;
    int i = 0;

    do {
        if (message->id) {
            message->flags &= ~1;
        }
        i++;
        message++;
    } while (i < SAVED_MAIL_COUNT);
}
