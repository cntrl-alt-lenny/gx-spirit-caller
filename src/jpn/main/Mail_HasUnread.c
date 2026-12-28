#include "../game/scene2d.h"

extern SavedMail gSave_Mail[];      /* gSave.mail */

int Mail_HasUnread(void) {
    int found = 0;
    SavedMail *message;
    int i;

    message = gSave_Mail;
    for (i = 0; i < SAVED_MAIL_COUNT; i++, message++) {
        if (message->id != 0) {
            if (message->read == 0) {
                found = 1;
                break;
            }
        }
    }
    return found;
}
