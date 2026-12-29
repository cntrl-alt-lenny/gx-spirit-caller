#include "../game/scene2d.h"

int Mail_TakeNew(void) {
    int found = 0;
    SavedMail *message;
    int i;

    message = gSave.mail;
    for (i = 0; i < SAVED_MAIL_COUNT; i++, message++) {
        if (message->id != 0) {
            if (message->announced == 0) {
                message->announced = 1;
                found = 1;
            }
        }
    }
    return found;
}
