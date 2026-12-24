/* Loads a picture to BG0 and starts its effect. Effects 1 to 4 have another picture behind it, on
 * BG1; that file stays in memory, because its colours can change. */
#include <nitro/mi.h>

#include "../game/ov000_story.h"

/* Plain constants give other instructions. */
typedef enum { BACK_TILES = 2, FRONT_TILES = 5 } BackgroundTiles;

void Ov000_LoadBackground(int variant, int picture, int partOfDay) {
    Background *background = &data_ov000_021c74b4;
    BackgroundTiles frontTiles = FRONT_TILES;
    BackgroundTiles backTiles = BACK_TILES;
    BackgroundLoad load;
    char path[32];
    char *colours;

    gOv000_Story.background.frontLoaded = 0;
    if (gOv000_Story.background.backFile) {
        Task_Invoke(background->backFile);
        Task_Invoke(background->backColours);
        background->backColours = 0;
        background->backFile = 0;
    }
    background->scroll = 0;
    REG_DB_BG0OFS = 0;
    switch (picture) {
    case PICTURE_RISING:
        Ov000_StartRisingEffect();
        break;
    case PICTURE_SWINGING:
        Ov000_StartSwingingEffect();
        break;
    default:
        background->time = 0;
        background->effect = EFFECT_NONE;
        break;
    }
    background->loadedVariant = variant;
    background->loadedPicture = picture;
    background->loadedPartOfDay = partOfDay;
    background->loadedEffect = background->effect;

    Ov000_WriteBackgroundPath(variant, picture, partOfDay, 0, path);
    REG_DB_BG0CNT = (REG_DB_BG0CNT & BGCNT_KEEP) | (BG_MAP(6) | BG_256_COLOURS)
        | (frontTiles << 2) | BG_SLOT_PLUS_2;
    MIi_CpuClearFast(0, (char *)Layer_GetMap(LAYER_DB_BG0) + 0x800, 0x800);
    MIi_CpuClearFast(0, Layer_GetTiles(LAYER_DB_BG0), 0x20);
    GraphicsLoad_Init(&load);
    load.file = File_Load(path, 4, 0);
    load.layer = LAYER_DB_BG0;
    load.x = 0;
    load.y = 0;
    load.map = 0;
    load.tileOffset = 0;
    load.paletteOffset = 0;
    load.useExtendedPalette = 1;
    load.extendedSlot = 7;
    GraphicsLoad_Run(&load);
    REG_DB_BG0CNT = (REG_DB_BG0CNT & ~BGCNT_PRIORITY) | 2;
    colours = GraphicsFile_FindBlock(load.file, FILE_PART_PALETTE);
    Copy32(colours + 12, gOv000_BackgroundColours, 0x200);
    Copy32(colours + 12, gOv000_ShiftedColours, 0x200);
    background->flags |= FRONT_LOADED | FRONT_COLOURS_WAITING;
    Task_InvokeLocked(load.file);

    switch (background->effect) {
    case EFFECT_SCROLLING:
    case EFFECT_SCROLLING_SWINGING:
    case EFFECT_TURNING:
    case EFFECT_4:
        REG_DB_BG1CNT = (REG_DB_BG1CNT & BGCNT_KEEP) | (BG_MAP(7) | BG_256_COLOURS)
            | (backTiles << 2) | BG_SLOT_PLUS_2;
        Ov000_WriteBackgroundPath(variant, picture, partOfDay, background->effect, path);
        MIi_CpuClearFast(0, Layer_GetMap(LAYER_DB_BG1), 0x800);
        GraphicsLoad_Init(&load);
        load.file = File_Load(path, 4, 0);
        load.layer = LAYER_DB_BG1;
        load.x = 0;
        load.y = 0;
        load.map = 0;
        load.tileOffset = 0;
        load.paletteOffset = 0x200;
        load.useExtendedPalette = 1;
        load.extendedSlot = 7;
        GraphicsLoad_Run(&load);
        background->backFile = load.file;
        Ov000_ShowPlanes(1, PLANE_BG1);
        background->backColoursWaiting = 1;
        REG_DB_BG1CNT = (REG_DB_BG1CNT & ~BGCNT_PRIORITY) | 3;
        colours = GraphicsFile_FindBlock(load.file, FILE_PART_PALETTE);
        background->backColours = Task_PostLocked(0x200, 4, 0);
        Copy32(colours + 12, background->backColours, 0x200);
        break;
    case EFFECT_NONE:
    default:
        Ov000_HidePlanes(1, PLANE_BG1);
        background->backFile = 0;
        background->backColoursWaiting = 0;
        break;
    }
}
