typedef struct {
    char pad[0x900];
    unsigned int pad2 : 24;
    unsigned int bit24 : 1;
    unsigned int pad3 : 7;
} SysWork0201be64;

extern void *GetSystemWork(void);
extern int SysWork_GetPartOfDay(void);

int SysWork_CanSleep(void) {
    SysWork0201be64 *system = GetSystemWork();
    if (SysWork_GetPartOfDay() != 2) {
        goto ret0;
    }
    if (system->bit24 == 0) {
        return 1;
    }
ret0:
    return 0;
}
