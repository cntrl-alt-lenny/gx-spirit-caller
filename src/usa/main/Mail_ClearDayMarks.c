#include "../game/mail_tables.h"
#include "../game/scene2d.h"

void Mail_ClearDayMarks(void) {
    SavedMail *message = gSave.mail;
    int i = 0;

    do {
        if (message->id) {
            message->flags &= ~1;
        }
        i++;
        message++;
    } while (i < SAVED_MAIL_COUNT);
}
