#include "../game/duelist.h"
#include "../game/scene2d.h"
#include "../game/system_calls.h"
#include "../game/script_names.h"

char *Duelist_GetNameVariant(int duelist, int shortName) {
    SpiritNames names = gSpiritDuelistNames;
    int base;

    if (Duelist_IsSpirit(duelist) != 0) {
        return names.v[duelist - 0x4c];
    }
    base = 0x578;
    if (shortName != 0) {
        base += 0x64;
    }
    switch (duelist) {
    case 0x5e:
        duelist = 3;
        break;
    case 0x5f:
        duelist = 0x3a;
        break;
    }
    return GameText_Get(base + duelist);
}
