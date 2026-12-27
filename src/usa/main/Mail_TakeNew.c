#include "../game/scene2d.h"

extern SavedMail data_02106730[];      /* gSave.mail */

int Mail_TakeNew(void) {
    int found = 0;
    SavedMail *message;
    int i;

    message = data_02106730;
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
