#include "game/ov002_areas.h"
#include "ov002_core.h"
void Ov002_ListCardsForAncientTelescope(int player, int unused1, int unused2) {
    int i = 0;
    int p = 1 - player;
    char *base = (char *)data_ov002_022cf16c + (p & 1) * 0x868;
    for (; (unsigned int)i < *(unsigned int *)(base + 0x10) && i < 5; i++) {
        Ov002_AddToCardList(p, DECK, i);
    }
}
