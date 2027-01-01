#include "../game/display_load.h"
#include "../game/vram_banks.h"
#include "../game/ov022_core.h"
#include <nitro/gx_load.h>

/*
 * GX_BeginLoadBGExtPltt  opens the extended palettes of the main engine
 * GX_LoadBGExtPltt  copies to them
 * GX_EndLoadBGExtPltt  closes them
 * Vram_BeginSubBgPaletteLoad  open the sub engine palettes
 * GXS_LoadBGExtPltt  copy colours to them
 * Vram_EndSubBgPaletteLoad  close them
 */

/* Slots 2 and 3 of the extended palettes: the backgrounds use slot 2. */
#define SLOT_OFFSET(n) ((n) * 0x2000)

/* Called at each vertical blank: sends the colours of the backgrounds and the sprites. */
void Ov022_VBlank(void) {
    GameOver *game = &gOv022_GameOver;
    int i;
    SpriteList *screen;

    if (gOv022_GameOver_ColoursChangedBase.coloursChanged == 1) {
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
