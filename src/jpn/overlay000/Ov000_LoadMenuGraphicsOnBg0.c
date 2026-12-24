/* The same as Ov000_LoadMenuGraphics for scenes that need BG3: the menu is on BG0. */
#include <nitro/gx_load.h>
#include <nitro/mi.h>

#include "../game/ov000_story.h"

void Ov000_LoadMenuGraphicsOnBg0(int size) {
    BackgroundLoad load;
    MenuPictures pictures = gOv000_MenuPicturesOnBg0;
    SpriteFiles files;
    int i;
    Ov000Button *button;
    void *label;                    /* a Label; with that type the registers differ */

    REG_BG2CNT = (REG_BG2CNT & BGCNT_KEEP) | BG_MAP(7);
    REG_BG0CNT = (REG_BG0CNT & BGCNT_KEEP) | (BG_MAP(6) | BG_SLOT_PLUS_2);
    MIi_CpuClearFast(0, Layer_GetMap(LAYER_BG2), 0x800);
    REG_BG2OFS = 0;
    REG_BG0OFS = 0;
    GraphicsLoad_Init(&load);
    load.file = File_Load(pictures.paths[size], 4, 0);
    load.layer = LAYER_BG0;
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
    Ov000_SetLabelPosition(label, gOv000_LabelPositionOnBg0);
    GX_LoadOBJPltt(data_020b4654, 0x1c0, 0x20);

    files = gOv000_ButtonFilesOnBg0;
    func_0201e78c();
    SpriteSet_Load(&data_ov000_021c74e4.iconAnimations, &data_ov000_021c74e8, data_ov000_021c752c,
        0x1dc00, 0x1e0, ENGINE_MAIN, &files, 0, 0x20, gOv000_Story.window.iconsLoaded[0]);
    button = data_ov000_021c7638;
    /* The original compares unsigned. */
    for (i = 0; (u32)i < BACK_BUTTONS; i++, button++) {
        Ov000_InitButton(button, gOv000_BackButtonPlacesOnBg0.buttons[i].x,
            gOv000_BackButtonPlacesOnBg0.buttons[i].y, gOv000_BackButtonSizesOnBg0[i].x,
            gOv000_BackButtonSizesOnBg0[i].y);
        Ov000_SetButtonDraw(button, gOv000_BackButtonDrawsOnBg0[i]);
        Ov000_SetButtonAnimation(button, gOv000_BackButtonAnimationsOnBg0.buttons[i].animation,
            gOv000_BackButtonAnimationsOnBg0.buttons[i].frame);
        button->id = (u8)i;
    }
}
