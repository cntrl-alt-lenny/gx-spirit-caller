/* Loads a picture to BG0 and starts its effect. Effects 1 to 4 have another picture behind it, on
 * BG1; that file stays in memory, because its colours can change. */
#include <nitro/mi.h>

#include "game/ov000_story.h"

/* Plain constants give other instructions. */
typedef enum { BACK_TILES = 2, FRONT_TILES = 5 } BackgroundTiles;

void Ov000_LoadBackground(int variant, int picture, int partOfDay) {
    Background *background = &gOv000_Story_Background;
    BackgroundTiles frontTiles = FRONT_TILES;
    BackgroundTiles backTiles = BACK_TILES;
    GraphicsLoadRequest load;
    char path[32];
    u16 *colours;

    gOv000_Story.background.frontLoaded = 0;
    if (gOv000_Story.background.backFile) {
        Memory_Free(background->backFile);
        Memory_Free(background->backColours);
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
        | BG_TILES(frontTiles) | BG_SLOT_PLUS_2;
    MIi_CpuClearFast(0, (char *)Layer_GetMap(LAYER_DB_BG0) + MAP_SIZE, MAP_SIZE);
    /* 32 bytes: half a tile, as this layer has 256 colours. */
    MIi_CpuClearFast(0, Layer_GetTiles(LAYER_DB_BG0), 32);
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
    colours = FILE_COLOURS(load.file);
    Copy32(colours, gOv000_BackgroundColours, EXTENDED_PALETTE_SIZE);
    Copy32(colours, gOv000_ShiftedColours, EXTENDED_PALETTE_SIZE);
    background->flags |= FRONT_LOADED | FRONT_COLOURS_WAITING;
    Memory_FreeBlock(load.file);

    switch (background->effect) {
    case EFFECT_SCROLLING:
    case EFFECT_SCROLLING_SWINGING:
    case EFFECT_TURNING:
    case EFFECT_4:
        REG_DB_BG1CNT = (REG_DB_BG1CNT & BGCNT_KEEP) | (BG_MAP(7) | BG_256_COLOURS)
            | BG_TILES(backTiles) | BG_SLOT_PLUS_2;
        Ov000_WriteBackgroundPath(variant, picture, partOfDay, background->effect, path);
        MIi_CpuClearFast(0, Layer_GetMap(LAYER_DB_BG1), MAP_SIZE);
        GraphicsLoad_Init(&load);
        load.file = File_Load(path, 4, 0);
        load.layer = LAYER_DB_BG1;
        load.x = 0;
        load.y = 0;
        load.map = 0;
        load.tileOffset = 0;
        load.paletteOffset = EXTENDED_PALETTE_SIZE;
        load.useExtendedPalette = 1;
        load.extendedSlot = 7;
        GraphicsLoad_Run(&load);
        background->backFile = load.file;
        Ov000_ShowPlanes(SCREEN_SUB, PLANE_BG1);
        background->backColoursWaiting = 1;
        REG_DB_BG1CNT = (REG_DB_BG1CNT & ~BGCNT_PRIORITY) | 3;
        colours = FILE_COLOURS(load.file);
        background->backColours = Memory_AllocForGroup(EXTENDED_PALETTE_SIZE, 4, 0);
        Copy32(colours, background->backColours, EXTENDED_PALETTE_SIZE);
        break;
    case EFFECT_NONE:
    default:
        Ov000_HidePlanes(SCREEN_SUB, PLANE_BG1);
        background->backFile = 0;
        background->backColoursWaiting = 0;
        break;
    }
}
