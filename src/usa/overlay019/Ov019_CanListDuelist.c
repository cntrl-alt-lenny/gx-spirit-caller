#include "../game/ov019_core.h"

/* Says whether a duelist may be in the list. Some numbers are the same person; of those only the
 * first one found gets in. */
int Ov019_CanListDuelist(DuelistList *list, int duelist, int count) {
    int person = Duelist_GetPerson(duelist);
    int i;

    switch (duelist) {
    case 0x34:
    case 0x3a:
    case 0x40:
    case 0x5f:
        return 0;
    }
    switch (person) {
    case DUELIST_SYRUS:
    case DUELIST_CHUMLEY:
    case DUELIST_CHAZZ:
    case DUELIST_ZANE:
    case DUELIST_BLAIR:
    case 59:
    case 67:
        for (i = 0; i < count; i++) {
            if (person == Duelist_GetPerson(list->entries[i].duelist)) {
                return 0;
            }
        }
        return 1;
    case DUELIST_JADEN:
    case 4:
    case 6:
    case 8:
    case 9:
    case 12:
    case 13:
    case 14:
    case 15:
    case 17:
    case DUELIST_HASSLEBERRY:
    case DUELIST_CROWLER:
    case 27:
    case 28:
    case 37:
    case 38:
    case 41:
    case 48:
    case 49:
    case 53:
    case 54:
    case DUELIST_DON_ZALOOG:
    case 56:
    case 57:
    case 60:
    case 61:
    case 62:
    case DUELIST_DARK_ZANE:
    case 64:
    case 65:
    case 66:
        return 1;
    default:
        return 0;
    }
}
