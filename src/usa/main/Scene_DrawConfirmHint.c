/* Blink the prompt every 16 frames. Clearing it takes two rows of tiles. */
#include <nitro/g2.h>
#include <nitro/mi.h>
#include "../game/scene2d.h"

extern char data_020c43e4[];

int Scene_DrawConfirmHint(void) {
    if (gSharedState.frame & 0x10) {
        void *tiles = G2_GetBG1CharPtr();
        Text_Draw(&gTextState, data_020c43e4, tiles, 192, 176, 10);
    } else {
        Fill32(0, (char *)G2_GetBG1CharPtr() + 0x5b00, 0x100);
        Fill32(0, (char *)G2_GetBG1CharPtr() + 0x5f00, 0x100);
    }
    return 1;
}
