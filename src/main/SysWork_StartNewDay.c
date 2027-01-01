#include "game/deck.h"
#include "game/mail_tables.h"
#include "game/shop_stock.h"
#include "game/system_calls.h"
#include "game/scene2d.h"

/* Ends the day: the shop, the duelists, the ships, the spirits and the mail change to the next one.
 * The ships are prepared here for the weekday that comes. */
void SysWork_StartNewDay(void) {
    int i;
    DuelistState *person = GetSystemWork()->people;
    unsigned char *base;

    /* The shop sells twice a day. The lower bits of shopFlags count what it has done already. */
    for (i = 0; i < 2 - (gSave.shopFlags & 3); i++) {
        PackShop_SellSome();
    }
    gSave.shopFlags = 0;
    /* Resets duelsToday of the 86 people. The original makes nine steps more, past the end of the
     * array: they clear the same bits in event.flags, in seven words of the unknown space after it
     * and, last, in the word at 0x8e0, where visitEventSeen is one of them. */
    for (i = 0; i < 95; i++, person++) {
        person->duelsToday = 0;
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
    for (i = 0; i < (int)(sizeof(gSave.spiritStates) / sizeof(gSave.spiritStates[0])); i++) {
        if (gSave.spiritStates[i].rest != 0) {
            --gSave.spiritStates[i].rest;
        }
    }
    Mail_ClearDayMarks();
    SysWork_AddDays(1);
    /* Starting at packs changes the address calculation. Keep the save base here. */
    base = (unsigned char *)&gSave;
    for (i = 0; i < PACK_COUNT; i++, base += sizeof(SavedPack)) {
        Pack_UpdateState(i + 1);
        /* The packs that are sold while a ship is there have a full stock every day. */
        switch (i) {
        case 6 - 1:
        case 14 - 1:
        case 16 - 1:
        case 17 - 1:
            PACK_AT(base)->stock = PACK_FULL_STOCK;
            break;
        }
    }
}
