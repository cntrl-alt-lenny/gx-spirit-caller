#include "game/deck.h"
#include "game/mail_tables.h"
#include "game/shop_stock.h"
#include "game/system_calls.h"
#include "game/scene2d.h"

#define PACK_AT(base) ((SavedPack *)((base) + (u32)&((Save *)0)->packs))

/* DuelistState.duelsToday: the offset of its word in the record, and its bits there. */
#define DUELS_TODAY_WORD 0x10
#define DUELS_TODAY_MASK 0xff0

/* Ends the day: the shop, the duelists, the ships, the spirits and the mail change to the next one.
 * The ships are prepared here for the weekday that comes. */
void SysWork_StartNewDay(void) {
    int i;
    unsigned char *record = (unsigned char *)GetSystemWork();
    unsigned char *base;

    /* The shop sells twice a day. The lower bits of shopFlags count what it has done already. */
    for (i = 0; i < 2 - (gSave.shopFlags & 3); i++) {
        PackShop_SellSome();
    }
    gSave.shopFlags = 0;
    /* Resets duelsToday of the 86 people. The original makes nine steps more, past the end of
     * people: they clear the same bits in event.flags, in seven words of the unknown space after it
     * and, last, in the word at 0x8e0, where visitEventSeen is one of them. So this goes by offsets
     * in the whole record. */
    for (i = 0; i < 95; i++, record += sizeof(DuelistState)) {
        *(u32 *)(record + DUELS_TODAY_WORD) &= ~DUELS_TODAY_MASK;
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
