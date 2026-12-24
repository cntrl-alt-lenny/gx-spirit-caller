#include "../game/ov000_story.h"

char *Ov000_GetDuelistName(int duelist, int unused) {
    return Duelist_GetShortName(duelist);
}
