#include "../game/ov008_core.h"

/* The sign on a new pack, in the player's language. It has another look for the newest packs. */
void Ov008_DrawNewSign(int x, int y, int state) {
    u32 language = data_02104e6c.language;
    int look;

    if (state <= PACK_OLD) {
        return;
    }
    if (language != 0) {
        language--;
    }
    switch (state) {
    case PACK_NEW:
        y += 4;
        look = 0;
        break;
    case PACK_NEWER:
    case PACK_NEWEST:
        x -= 3;
        look = 1;
        break;
    }
    Ov008_AddSprites(x, y, SPRITES_BUTTONS, look + (language * 2 + ANIMATION_NEW), 0,
        BUTTONS_PICTURE, BUTTONS_COLOURS, 0);
}
