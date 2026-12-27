#include "../game/scene2d.h"

extern unsigned char data_0210666c[];
extern void Pack_UpdateState(int pack);
extern void PackShop_PlanDelivery(void);
extern void PackShop_TakeDelivery(void);
extern void PackShop_SellSome(void);
extern void Mail_ClearDayMarks(void);
extern void SysWork_AddDays(int days);
extern int SysWork_GetWeekdayAfter(int days);
extern int SysWork_GetWeekday(void);
extern void SysWork_ResetShipPoints(void);
extern int SysWork_IsFirstShipDue(int);
extern int SysWork_CheckFirstShip(void);
extern int SysWork_IsSecondShipDue(int);
extern int SysWork_CheckSecondShip(void);
extern char *MapPlace_GetBits(void);

void SysWork_StartNewDay(void) {
    int i;
    char *sw = GetSystemWork();
    unsigned char *base;

    for (i = 0; i < 2 - (*(unsigned short *)(data_0210666c + 0x5c) & 3); i++) {
        PackShop_SellSome();
    }
    *(unsigned short *)(data_0210666c + 0x5c) = 0;
    /* The original resets duelsToday 95 times, beyond the 86 entries in SavedSystem.people. */
    for (i = 0; i < 95; i++, sw += sizeof(DuelistState)) {
        *(unsigned int *)(sw + 0x10) &= ~0xff0;
    }
    switch (SysWork_GetWeekday()) {
    case 1:
        PackShop_PlanDelivery();
        break;
    case 2:
        PackShop_TakeDelivery();
        break;
    case 5:
        if (SysWork_IsSecondShipDue(SysWork_GetWeekdayAfter(1))) {
            *(unsigned int *)MapPlace_GetBits() |= 0x4000;
        }
        break;
    case 6:
        if (SysWork_CheckSecondShip()) {
            *(unsigned int *)MapPlace_GetBits() &= ~0x4000;
        }
        if (SysWork_IsFirstShipDue(SysWork_GetWeekdayAfter(1))) {
            *(unsigned int *)MapPlace_GetBits() |= 0x2000;
        }
        break;
    case 0:
        if (SysWork_CheckFirstShip()) {
            SysWork_ResetShipPoints();
            *(unsigned int *)MapPlace_GetBits() &= ~0x2000;
        }
        break;
    }
    for (i = 0; i < 16; i++) {
        if (gSave.spiritStates[i].rest != 0) {
            --gSave.spiritStates[i].rest;
        }
    }
    Mail_ClearDayMarks();
    SysWork_AddDays(1);
    base = (unsigned char *)&gSave;
    for (i = 0; i < 26; i++, base += sizeof(SavedPack)) {
        Pack_UpdateState(i + 1);
        switch (i) {
        case 5:
        case 13:
        case 15:
        case 16:
            ((SavedPack *)(base + 0x156c))->stock = 50;
            break;
        }
    }
}
