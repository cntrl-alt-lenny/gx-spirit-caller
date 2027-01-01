#include "game/duelist.h"
#include "game/duelist_names.h"
#include "game/scene2d.h"
#include "game/system_calls.h"
#include "game/script_names.h"

char *Duelist_GetNameVariant(int duelist, int shortName) {
    SpiritNames names = gSpiritDuelistNames;
    int base;

    if (Duelist_IsSpirit(duelist) != 0) {
        return names.v[duelist - 76];   /* 76 is the first spirit */
    }
    base = TEXT_DUELISTS;
    if (shortName != 0) {
        base += TEXT_DUELISTS_SHORT - TEXT_DUELISTS;
    }
    /* The last two have the names of other duelists. */
    switch (duelist) {
    case 94:
        duelist = 3;
        break;
    case 95:
        duelist = 58;
        break;
    }
    return GameText_Get(base + duelist);
}
