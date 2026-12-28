#include "../game/save_io.h"

enum { MAIL_ALREADY_READ = 0x79, TITLE_ALL_MAIL = 10 };

/* The end of gSave, which the original addresses by a label of its own. */
extern struct {
    char pad00[0xb6];
    u16 nextMail;
} data_0210685c;

extern int PlayerTitle_IsUnlocked(int title);
extern u16 SysWork_GetDay(void);

/* Puts a mail in the mailbox. Each ID can come once; the oldest mail is overwritten when the box is
 * full. The last ID that was still open brings a title. */
void Mail_Add(int id, int value) {
    Save *save = &gSave;
    SavedMail *mail = &gSave.mail[data_0210685c.nextMail];
    int i, empty;

    if (!(gSave.openMail[id >> 5] & (1 << (id & 31)))) {
        return;
    }
    mail->id = id;
    mail->day = SysWork_GetDay();
    mail->unk0 = 0;
    if (id != MAIL_ALREADY_READ) {
        mail->today = 1;
        mail->read = 0;
        mail->announced = 0;
    } else {
        mail->today = 0;
        mail->read = 1;
        mail->announced = 1;
    }
    mail->value = value;
    if (save->mailCount < SAVED_MAIL_COUNT) {
        save->mailCount++;
    }
    save->nextMail = (save->nextMail + 1) % SAVED_MAIL_COUNT;
    save->openMail[id >> 5] &= ~(1 << (id & 31));
    if (PlayerTitle_IsUnlocked(TITLE_ALL_MAIL) != 0) {
        return;
    }
    empty = 1;
    for (i = 0; i < 4; i++) {
        if (save->openMail[i] != 0) {
            empty = 0;
            break;
        }
    }
    if (empty == 1) {
        PlayerTitle_Unlock(TITLE_ALL_MAIL);
    }
}
