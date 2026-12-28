/* Loads the picture for a menu of this size, the label for the chosen line, and the back button.
 * The menu is on BG3 and its letters on BG2. */
#include <nitro/gx_load.h>
#include <nitro/mi.h>

#include "../game/ov000_story.h"

void Ov000_LoadMenuGraphics(int size) {
    GraphicsLoadRequest load;
    MenuPictures pictures = gOv000_MenuPictures;
    SpriteFiles files;
    int i;
    Ov000Button *button;
    void *label;                    /* a Label; with that type the registers differ */

    REG_BG2CNT = (REG_BG2CNT & BGCNT_KEEP) | BG_MAP(7);
    REG_BG3CNT = (REG_BG3CNT & BGCNT_KEEP) | BG_MAP(6);
    MIi_CpuClearFast(0, Layer_GetMap(LAYER_BG2), MAP_SIZE);
    REG_BG2OFS = 0;
    REG_BG3OFS = 0;
    GraphicsLoad_Init(&load);
    load.file = File_Load(pictures.paths[size], 4, 0);
    load.layer = LAYER_BG3;
    load.x = 0;
    load.y = 0;
    load.map = 0;
    load.tileOffset = TILE_SIZE;
    load.unk20 = PALETTE_SIZE;
    load.paletteOffset = 12 * PALETTE_SIZE;
    GraphicsLoad_Run(&load);
    Task_InvokeLocked(load.file);

    gOv000_Story.window.size = size;
    label = &gOv000_Story_WindowLabel;
    Ov000_InitLabel(label, 32, 2, 0x1d400, ENGINE_MAIN, 0, 16, 14, 10, 5);
    Ov000_SetLabelPosition(label, gOv000_LabelPosition);
    GX_LoadOBJPltt(data_020b4654, 14 * PALETTE_SIZE, PALETTE_SIZE);

    files = gOv000_ButtonFiles;
    Sprite_DoNothing();
    /* The last argument is the icons' first file, not a place for the two files of the buttons
     * (compare Ov000_LoadWindowGraphics). */
    SpriteSet_Load(&gOv000_Story_Window.iconAnimations, &gOv000_Story_IconCells, gOv000_WindowButtons,
        0x1dc00, 15 * PALETTE_SIZE, ENGINE_MAIN, &files, 0, PALETTE_SIZE,
        gOv000_Story.window.iconsLoaded[0]);
    button = gOv000_BackButtons;
    /* The original compares unsigned. */
    for (i = 0; (u32)i < BACK_BUTTONS; i++, button++) {
        Ov000_InitButton(button, gOv000_BackButtonPlaces.buttons[i].x,
            gOv000_BackButtonPlaces.buttons[i].y, gOv000_BackButtonSizes.buttons[i].x,
            gOv000_BackButtonSizes.buttons[i].y);
        Ov000_SetButtonDraw(button, gOv000_BackButtonDraws.buttons[i]);
        Ov000_SetButtonAnimation(button, gOv000_BackButtonAnimations[i].animation,
            gOv000_BackButtonAnimations[i].frame);
        button->id = (u8)i;
    }
}
