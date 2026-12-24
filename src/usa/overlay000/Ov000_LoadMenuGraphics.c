/* Loads the picture for a menu of this size, the label for the chosen line, and the back button.
 * The menu is on BG3 and its letters on BG2. */
#include <nitro/gx_load.h>
#include <nitro/mi.h>

#include "../game/ov000_story.h"

void Ov000_LoadMenuGraphics(int size) {
    BackgroundLoad load;
    MenuPictures pictures = gOv000_MenuPictures;
    SpriteFiles files;
    int i;
    Ov000Button *button;
    void *label;                    /* a Label; with that type the registers differ */

    REG_BG2CNT = (REG_BG2CNT & BGCNT_KEEP) | BG_MAP(7);
    REG_BG3CNT = (REG_BG3CNT & BGCNT_KEEP) | BG_MAP(6);
    MIi_CpuClearFast(0, Layer_GetMap(LAYER_BG2), 0x800);
    REG_BG2OFS = 0;
    REG_BG3OFS = 0;
    GraphicsLoad_Init(&load);
    load.file = File_Load(pictures.paths[size], 4, 0);
    load.layer = LAYER_BG3;
    load.x = 0;
    load.y = 0;
    load.map = 0;
    load.tileOffset = 0x20;
    load.unk20 = 0x20;
    load.paletteOffset = 0x180;
    GraphicsLoad_Run(&load);
    Task_InvokeLocked(load.file);

    gOv000_Story.window.size = size;
    label = &data_ov000_021c755c;
    Ov000_InitLabel(label, 32, 2, 0x1d400, ENGINE_MAIN, 0, 16, 14, 10, 5);
    Ov000_SetLabelPosition(label, gOv000_LabelPosition);
    GX_LoadOBJPltt(data_020b4654, 0x1c0, 0x20);

    files = gOv000_ButtonFiles;
    func_0201e78c();
    SpriteSet_Load(&data_ov000_021c74e4.iconAnimations, &data_ov000_021c74e8, data_ov000_021c752c,
        0x1dc00, 0x1e0, ENGINE_MAIN, &files, 0, 0x20, gOv000_Story.window.iconsLoaded[0]);
    button = data_ov000_021c7638;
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
