/* Send the special mail only on the first successful weekday check. */
typedef struct {
    unsigned int lo9 : 9;
    unsigned int sentMail : 1;
    unsigned int hi22 : 22;
} Field8f8_bits;

typedef struct {
    char pad[0x8f8];
    Field8f8_bits field8f8;
} SysWork0201a3ec;

extern void *GetSystemWork(void);
extern int SysWork_GetWeekday(void);
extern int SysWork_IsFirstShipDue(int);
extern void Mail_SendSpecial(int index);

int SysWork_CheckFirstShip(void) {
    SysWork0201a3ec *system = GetSystemWork();
    int present;

    present = SysWork_IsFirstShipDue(SysWork_GetWeekday());
    if (present != 0) {
        if (system->field8f8.sentMail == 0) {
            system->field8f8.sentMail = 1;
            Mail_SendSpecial(4);
        }
    }
    return present;
}
