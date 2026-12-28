/* Send the special mail only on the first successful weekday check. */
typedef struct {
    unsigned int low : 10;
    unsigned int sentMail : 1;
    unsigned int high : 21;
} Flags;

typedef struct {
    char pad[0x8f8];
    Flags flags;
} SystemWork;

struct SavedSystem;
extern struct SavedSystem *GetSystemWork(void);
extern int SysWork_GetWeekday(void);
extern int SysWork_IsSecondShipDue(int weekday);
extern void Mail_SendSpecial(int index);

int SysWork_CheckSecondShip(void) {
    SystemWork *work = (SystemWork *)GetSystemWork();
    int present;

    present = SysWork_IsSecondShipDue(SysWork_GetWeekday());
    if (present != 0) {
        if (work->flags.sentMail == 0) {
            work->flags.sentMail = 1;
            Mail_SendSpecial(5);
        }
    }
    return present;
}
