#include "../game/scene2d.h"

extern void Pack_UpdateState(int pack);
extern void PackShop_PlanDelivery(void);
extern void PackShop_TakeDelivery(void);
extern void PackShop_SellSome(void);
extern void Mail_ClearDayMarks(void);
extern void SysWork_AddDays(u32 days);
extern int SysWork_GetWeekdayAfter(int days);
extern int SysWork_GetWeekday(void);
extern void SysWork_ResetShipPoints(void);
extern int SysWork_IsFirstShipDue(int weekday);
extern int SysWork_CheckFirstShip(void);
extern int SysWork_IsSecondShipDue(int weekday);
extern int SysWork_CheckSecondShip(void);
extern u32 *MapPlace_GetBits(void);

#define DUELS_TODAY 0xff0               /* DuelistState.duelsToday in the word at 0x10 */
#define PACK_AT(base) ((SavedPack *)((base) + (u32)&((Save *)0)->packs))

/* Ends the day: the shop, the duelists, the ships, the spirits and the mail change to the next one.
 * The ships are prepared here for the weekday that comes. */
void SysWork_StartNewDay(void) {
    int i;
    char *record = (char *)GetSystemWork();     /* starts with SavedSystem.people */
    unsigned char *base;

    /* The shop sells twice a day. The lower bits of shopFlags count what it has done already. */
    for (i = 0; i < 2 - (gSave.shopFlags & 3); i++) {
        PackShop_SellSome();
    }
    gSave.shopFlags = 0;
    /* Resets duelsToday of the 86 people. The original makes nine steps more: they clear the same bits
     * in event.flags, in the unknown space after it and, last, in the word with visitEventSeen. */
    for (i = 0; i < 95; i++, record += sizeof(DuelistState)) {
        *(u32 *)(record + 0x10) &= ~DUELS_TODAY;
    }
    switch (SysWork_GetWeekday()) {
    case MONDAY:
        PackShop_PlanDelivery();
        break;
    case TUESDAY:
        PackShop_TakeDelivery();
        break;
    case FRIDAY:
        if (SysWork_IsSecondShipDue(SysWork_GetWeekdayAfter(1))) {
            *MapPlace_GetBits() |= PLACE_BIT_SECOND_SHIP;
        }
        break;
    case SATURDAY:
        if (SysWork_CheckSecondShip()) {
            *MapPlace_GetBits() &= ~PLACE_BIT_SECOND_SHIP;
        }
        if (SysWork_IsFirstShipDue(SysWork_GetWeekdayAfter(1))) {
            *MapPlace_GetBits() |= PLACE_BIT_FIRST_SHIP;
        }
        break;
    case SUNDAY:
        if (SysWork_CheckFirstShip()) {
            SysWork_ResetShipPoints();
            *MapPlace_GetBits() &= ~PLACE_BIT_FIRST_SHIP;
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
    /* Starting at packs changes the address calculation. Keep the save base here. */
    base = (unsigned char *)&gSave;
    for (i = 0; i < 26; i++, base += sizeof(SavedPack)) {
        Pack_UpdateState(i + 1);
        switch (i) {
        case 5:
        case 13:
        case 15:
        case 16:
            PACK_AT(base)->stock = 50;
            break;
        }
    }
}
