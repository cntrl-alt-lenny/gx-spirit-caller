#include "../game/ov008_core.h"
#include "../game/script_lists.h"

/* Sets the upper screen up for the first pack and starts the script of its background. */
void Ov008_InitInfo(void) {
    GraphicsLoadRequest load;
    void *file;

    MIi_CpuClearFast(0, gOv008_InfoPointer, sizeof(PackInfo));
    gOv008_InfoPointer->card = 0;
    gOv008_InfoPointer->pack = gOv008_Shop.packs[0].id;
    gOv008_InfoPointer->nameAreaWidth = 256;
    gOv008_InfoPointer->path[0] = 0;
    gOv008_InfoPointer->percent = gOv008_Shop.packs[0].percent;

    ScriptPlayer_Init();
    ScriptPlayer_SetOption(0, 1);
    ScriptPlayer_SetObjectLimit(OBJECT_3D, 8);
    Object3d_Init(8);
    TextureVram_Init(VRAM_A | VRAM_B, VRAM_E, 0x18000, 0, 0x3000);
    CardText_Init(LAYER_BG1, LAYER_BG2);

    /* The sign of Ov008_DrawNextPageSign. */
    file = File_Load(gOv008_PathPageLr, 4, 0);
    GraphicsLoad_Init(&load);
    load.layer = LAYER_BG1;
    load.file = file;
    load.map = -1;
    load.tileOffset = SIGN_TILE_OFFSET;
    load.paletteOffset = PALETTE_SIZE * 4;
    GraphicsLoad_Run(&load);
    Task_Invoke(file);

    gOv008_InfoPointer->background = Script_Open(gShopInfoBackgroundScript.words);
    Script_Start(gOv008_InfoPointer->background);
}
