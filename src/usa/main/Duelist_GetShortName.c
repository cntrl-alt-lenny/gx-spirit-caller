#include "../game/duelist.h"

char *Duelist_GetShortName(int duelist) {
    return Duelist_GetNameVariant(duelist, 1);
}
