#include "../game/scene2d.h"

extern struct {
    char pad00[0xb4];
    u16 mailCount;
} data_0210685c;
extern SavedMail data_02106730[];      /* gSave.mail */

/* Index zero is the most recent message. */
SavedMail *Mail_Get(int index) {
    Save *save = &gSave;
    SavedMail *mail = data_02106730;
    int slot;
    SavedMail *message;

    if (data_0210685c.mailCount == 0) {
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
