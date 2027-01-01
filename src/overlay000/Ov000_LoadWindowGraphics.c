/* Loads the window: the frame, the time bar, the colours and the sprites. BG2 has the frame and the
 * bar, BG3 the letters. */
#include <nitro/gx.h>
#include <nitro/gx_load.h>
#include <nitro/mi.h>

#include "game/ov000_story.h"

int Ov000_LoadWindowGraphics(void) {
    GraphicsLoadRequest load;
    SpriteFiles iconFiles;
    SpriteFiles cursorFiles;
    StoryWindow *window = &gOv000_Story_Window;

    Ov000_HidePlanes(SCREEN_SUB, PLANE_BG2 | PLANE_BG3);
    Ov000_UpdateScreens();
    GXS_SetGraphicsMode(0);
    REG_DB_BG2CNT = (REG_DB_BG2CNT & BGCNT_KEEP) | (BG_MAP(1) | BG_256_COLOURS | BG_TILES(1));
    REG_DB_BG3CNT = (REG_DB_BG3CNT & BGCNT_KEEP) | (BG_MAP(3) | BG_TILES(4));
    MIi_CpuClearFast(0, Layer_GetMap(LAYER_DB_BG2), MAP_SIZE);
    MIi_CpuClearFast(0, Layer_GetMap(LAYER_DB_BG3), MAP_SIZE);
    /* The paths are padded to whole words. */
    gOv000_Story.window.frameFile = File_Load("/bustup/MojiWaku_2.LZ5bg\0\0\0", 4, 0);
    Ov000_LoadWindowFrame(1);

    if (!gOv000_Story.window.noBar) {
        GraphicsLoad_Init(&load);
        load.file = File_Load("/map/TimeBar.LZ5bg\0", 4, 0);
        load.layer = LAYER_DB_BG2;
        load.left = 0;
        load.right = 32;
        load.x = 0;
        load.y = 0;
        load.top = 0;
        load.bottom = 4;
        load.useArea = 1;
        load.map = -1;
        load.tileOffset = 0x2040;
        load.paletteOffset = 4 * EXTENDED_PALETTE_SIZE;
        load.useExtendedPalette = 1;
        load.extendedSlot = 7;
        GraphicsLoad_Run(&load);
        window->barFile = load.file;
        window->barColoursWaiting = 1;
    }
    GX_LoadBGPltt(gStoryMenuWindowPalette, MENU_PALETTE * PALETTE_SIZE, PALETTE_SIZE);
    GXS_LoadBGPltt(gStoryMenuWindowPalette, 0, PALETTE_SIZE);

    if (!window->spritesLoaded) {
        window->spritesLoaded = 1;
        if (window->iconAnimations != 0) {
            SpriteSet_Free(window->iconAnimations, window->icons, window->iconsLoaded);
        }
        iconFiles = gOv000_TextIconFiles;
        Sprite_DoNothing();
        SpriteSet_Load(&window->iconAnimations, &window->iconCells, window->icons, 0x1c000, 0x600,
            ENGINE_SUB, &iconFiles, 1, EXTENDED_PALETTE_SIZE, window->iconsLoaded);
        if (window->cursorAnimations != 0) {
            SpriteSet_Free(window->cursorAnimations, window->cursors, window->cursorsLoaded);
        }
        cursorFiles = gOv000_CursorFiles;
        Sprite_DoNothing();
        /* The banks of the icons are overwritten here; the members for the cursor stay empty. */
        SpriteSet_Load(&window->iconAnimations, &window->iconCells, window->cursors, 0x1c400, 0x1a0,
            ENGINE_MAIN, &cursorFiles, 0, PALETTE_SIZE, window->cursorsLoaded);
    }

    MIi_CpuClearFast(0, Layer_GetMap(LAYER_DB_BG3), MAP_SIZE);
    MIi_CpuClearFast(0, Layer_GetTiles(LAYER_DB_BG3), TILE_SIZE);
    if (!gOv000_Story.window.startsClosed) {
        Ov000_ShowWindow();
    } else {
        Ov000_SetWindowOpen(0);
    }
    REG_DB_BG2OFS = WINDOW_DOWN;
    REG_DB_BG3OFS = WINDOW_DOWN;
    REG_DB_BG1CNT = (REG_DB_BG1CNT & ~BGCNT_PRIORITY) | 2;
    REG_DB_BG2CNT = (REG_DB_BG2CNT & ~BGCNT_PRIORITY) | 1;
    REG_DB_BG3CNT = REG_DB_BG3CNT & ~BGCNT_PRIORITY;
    Ov000_HidePlanes(SCREEN_SUB, PLANE_BG2);
    return 1;
}
