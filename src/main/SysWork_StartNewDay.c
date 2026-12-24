extern char *GetSystemWork(void);
extern unsigned char data_0210674c[];
extern unsigned char gSave[];
extern void Pack_UpdateState(int);
extern void PackShop_PlanDelivery(void);
extern void PackShop_TakeDelivery(void);
extern void PackShop_SellSome(void);
extern void Mail_ClearDayMarks(void);
extern void SysWork_AddDays(int);
extern int SysWork_GetWeekdayAfter(int);
extern int SysWork_GetWeekday(void);
extern void func_0201a388(void);
extern int func_0201a3b8(int);
extern int func_0201a3ec(void);
extern int func_0201a454(int);
extern int func_0201a498(void);
extern char *MapPlace_GetBits(void);

typedef struct { unsigned short pad, timer; int other; } TimerEntry;
typedef struct { char pad[0xa80]; TimerEntry entries[16]; } Timers;
void SysWork_StartNewDay(void) {
    int i;
    char *sw = GetSystemWork();
    unsigned char *p;
    for (i = 0; i < 2 - (*(unsigned short *)(data_0210674c + 0x5c) & 3); i++) {
        PackShop_SellSome();
    }
    *(unsigned short *)(data_0210674c + 0x5c) = 0;
    for (i = 0; i < 0x5f; i++, sw += 0x18) {
        *(unsigned int *)(sw + 0x10) &= ~0xff0;
    }
    switch (SysWork_GetWeekday()) {
    case 1: PackShop_PlanDelivery(); break;
    case 2: PackShop_TakeDelivery(); break;
    case 5:
        if (func_0201a454(SysWork_GetWeekdayAfter(1))) {
            *(unsigned int *)MapPlace_GetBits() |= 0x4000;
        }
        break;
    case 6:
        if (func_0201a498()) {
            *(unsigned int *)MapPlace_GetBits() &= ~0x4000;
        }
        if (func_0201a3b8(SysWork_GetWeekdayAfter(1))) {
            *(unsigned int *)MapPlace_GetBits() |= 0x2000;
        }
        break;
    case 0:
        if (func_0201a3ec()) {
            func_0201a388();
            *(unsigned int *)MapPlace_GetBits() &= ~0x2000;
        }
        break;
    }
    for (i = 0; i < 0x10; i++) {
        if (((Timers *)gSave)->entries[i].timer != 0)
            --((Timers *)gSave)->entries[i].timer;
    }
    Mail_ClearDayMarks();
    SysWork_AddDays(1);
    p = gSave;
    for (i = 0; i < 0x1a; i++, p += 0x1c) {
        Pack_UpdateState(i + 1);
        switch (i) {
        case 5: case 13: case 15: case 16:
            p[0x156d] = 0x32;
            break;
        }
    }
}

