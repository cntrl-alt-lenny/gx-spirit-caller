#include "../game/scene2d.h"

/* Index zero is the most recent message. */
SavedMail *Mail_Get(int index) {
    Save *save = &gSave;
    SavedMail *mail = gSave.mail;
    int slot;
    SavedMail *message;

    if (SAVE_SPLIT_U16(0x19f0, mailCount) == 0) {
        return 0;
    }
    if (index >= save->mailCount) {
        return 0;
    }
    slot = (save->nextMail + (SAVED_MAIL_COUNT - 1 - index)) % SAVED_MAIL_COUNT;
    message = &mail[slot];
    if (message->id == 0) {
        return 0;
    }
    return message;
}
