#include "../game/card_text.h"
#include <nitro/mi.h>

void CardText_StartPage(int nextPage) {
    char *tiles = (char *)Layer_GetTiles(gCardText.foreground) + 0x4e0;

    MIi_CpuClearFast(0, tiles + 0x2000, 0x2d20);
    gCardText.hasMore = nextPage;
    gCardText.phase = PAGE_WAIT;
}
