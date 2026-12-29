#include "../game/duelist.h"
#include "../game/system_work.h"

unsigned int Duelist_GetUngivenClosetItemMask(int duelist) {
    DuelistState *record;
    unsigned int given;

    GetSystemWork();
    record = Duelist_GetState(duelist);
    given = record->givenItems;
    switch (duelist) {
    case 0x19:
    case 0x1b:
    case 0x1c:
    case 0x29:
    case 0x35:
    case 0x36:
    case 0x38:
    case 0x39:
    case 0x3a:
    case 0x3e:
    case 0x3f:
    case 0x48:
    case 0x5e:
        return ~given & 1;
    case 5:
    case 0x31:
    case 0x4b:
        return ~given & 3;
    default:
        return 0;
    }
}
