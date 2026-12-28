#include "ov004_wifi.h"

extern int G2d_ArrangeSpriteTiles(char *oam, int width, int height, int x, int y, int flag, int tile,
                         int type);

/* Sets up a sprite's entries so that they show a canvas at x, y. */
void Ov004_ArrangeCanvasSprite(UiCanvas *canvas, int x, int y, UiSprite *sprite, int priority) {
    char *oam = (char *)Ov004_GetSpriteEntry(sprite, 0);

    Ov004_SetSpriteEffect(sprite, UI_WHOLE_SPRITE, 0, 0);
    Ov004_SetSpritePalette(sprite, UI_WHOLE_SPRITE, 0, 0xf);
    Ov004_SetSpritePriority(sprite, UI_WHOLE_SPRITE, priority);
    G2d_ArrangeSpriteTiles(oam, canvas->width, canvas->height, x, y, 0, canvas->tile, 2);
}
