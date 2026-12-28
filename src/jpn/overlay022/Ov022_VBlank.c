#include "../game/ov022_core.h"
#include <nitro/gx_load.h>

extern void GX_BeginLoadBGExtPltt(void);        /* opens the extended palettes of the main engine */
extern void GX_LoadBGExtPltt(void *src, int offset, int size); /* copies to them */
extern void GX_EndLoadBGExtPltt(void);          /* closes them */
extern void Vram_BeginSubBgPaletteLoad(void);                /* the same three for the sub engine */
extern void Vram_EndSubBgPaletteLoad(void);

/* Slots 2 and 3 of the extended palettes: the backgrounds use slot 2. */
#define SLOT_OFFSET(n) ((n) * 0x2000)

/* Called at each vertical blank: sends the colours of the backgrounds and the sprites. */
void Ov022_VBlank(void) {
    GameOver *game = &gOv022_GameOver;
    int i;
    SpriteList *screen;

    if (data_ov022_021ac9c0.coloursChanged == 1) {
        game->coloursChanged = 0;
        GX_BeginLoadBGExtPltt();
        GX_LoadBGExtPltt(game->shownColours[UPPER], SLOT_OFFSET(2), sizeof(game->shownColours[0]));
        GX_EndLoadBGExtPltt();
        Vram_BeginSubBgPaletteLoad();
        GXS_LoadBGExtPltt(game->shownColours[LOWER], SLOT_OFFSET(2), sizeof(game->shownColours[0]));
        Vram_EndSubBgPaletteLoad();
    }
    screen = game->screens;
    for (i = 0; i < 2; screen++, i++) {
        NNS_G2dApplyOamManagerToHW(&screen->manager);
        NNS_G2dResetOamManagerBuffer(&screen->manager);
    }
}
