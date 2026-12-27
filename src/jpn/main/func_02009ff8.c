#include "../game/scene2d.h"

/* Each ID can arrive once. Receiving the last one unlocks title 10. */
typedef struct {
    char pad0[0xb6];
    u16 nextMail;                      /* Save.nextMail */
} SaveTail;

extern SaveTail data_0210685c;

extern int PlayerTitle_IsUnlocked(int title);
extern u16 SysWork_GetDay(void);

void Mail_Add(int id, int value) {
    Save *save = &gSave;
    SavedMail *event = &gSave.mail[data_0210685c.nextMail];
    int i, empty;

    if (!(gSave.openMail[id >> 5] & (1 << (id & 31)))) {
        return;
    }
    event->id = id;
    event->day = SysWork_GetDay();
    event->unk0 = 0;
    if (id != 0x79) {
        event->today = 1;
        event->read = 0;
        event->announced = 0;
    } else {
        event->today = 0;
        event->read = 1;
        event->announced = 1;
    }
    event->value = value;
    if (save->mailCount < SAVED_MAIL_COUNT) {
        save->mailCount++;
    }
    save->nextMail = (save->nextMail + 1) % SAVED_MAIL_COUNT;
    save->openMail[id >> 5] &= ~(1 << (id & 31));
    if (PlayerTitle_IsUnlocked(10) != 0) {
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
        PlayerTitle_Unlock(10);
    }
}
