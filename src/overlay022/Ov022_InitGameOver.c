#include "game/ov022_core.h"
#include "game/ov022_message_table.h"

static inline void setPlanes(int planes) {
    REG_DISPCNT = (REG_DISPCNT & ~PLANES_MASK) | PLANES(planes);
}

static inline void setSubPlanes(int planes) {
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~PLANES_MASK) | PLANES(planes);
}

/* Offsets that apply to the tiles and maps of all layers of the main engine. */
static inline void setTileBase(int base) {
    REG_DISPCNT = (REG_DISPCNT & ~0x07000000) | (base << 24);
}

static inline void setMapBase(int base) {
    REG_DISPCNT = (REG_DISPCNT & ~0x38000000) | (base << 27);
}

/* First step: clears everything, sets up the screens and works out when each letter comes. */
int Ov022_InitGameOver(void) {
    GameOver *game = &gOv022_GameOver;
    int i;
    int step;

    setPlanes(0);
    setSubPlanes(0);
    Fill32(0, game, sizeof(GameOver));
    NNS_FndInitAllocatorForExpHeap(&gOv022_Allocator.allocator, gMemoryState.heap, 4);
    Screen_Reset();
    GX_SetBankForLCDC(VRAM_ALL_BANKS);
    MIi_CpuClearFast(0, ALL_VRAM, ALL_VRAM_SIZE);
    GX_DisableBankForLCDC();
    NNS_G2dInitAnimCtrl(&gOv022_GameOver.unusedControl);
    Text_LoadHalfWidthFonts(12);
    NNS_G2dInitImageProxy(gOv022_ImageProxy);
    NNS_G2dInitImagePaletteProxy(gOv022_PaletteProxy);
    REG_POWCNT1 |= LCD_SWAP;

    /* The main engine: the upper screen. */
    MIi_CpuClearFast(ATTR0_HIDDEN, MAIN_OAM, OAM_SIZE);
    MIi_CpuClearFast(0, BG_PALETTE(0), PALETTES_SIZE);
    GX_SetBankForBG(VRAM_A);
    setTileBase(0);
    setMapBase(0);
    GX_SetBankForOBJ(VRAM_B);
    GX_SetBankForBGExtPltt(VRAM_F | VRAM_G);
    GX_SetGraphicsMode(1, 0, 0);
    REG_BG0CNT = (REG_BG0CNT & BGCNT_KEEP)
        | (BG_256_COLOURS | BG_MAP(30) | BG_TILES(0) | BG_SLOT_PLUS_2);
    REG_DISPCNT = (REG_DISPCNT & ~SPRITE_MAPPING_MASK) | SPRITE_MAPPING_1D_128K;
    SpriteList_Create(ENGINE_MAIN);
    NNS_G2dInitOamManagerModule();
    G2d_ReserveSpriteSlots(&gOv022_GameOver.screens[UPPER].manager, 0, 128, 0);

    /* The sub engine: the lower screen. */
    MIi_CpuClearFast(ATTR0_HIDDEN, SUB_OAM, OAM_SIZE);
    MIi_CpuClearFast(0, DB_BG_PALETTE(0), PALETTES_SIZE);
    GX_SetBankForSubBG(VRAM_C);
    GX_SetBankForSubBGExtPltt(VRAM_H);
    REG_DB_BG0CNT = (REG_DB_BG0CNT & BGCNT_KEEP)
        | (BG_256_COLOURS | BG_MAP(30) | BG_TILES(0) | BG_SLOT_PLUS_2);
    REG_DB_BG1CNT = (REG_DB_BG1CNT & BGCNT_KEEP)
        | (BG_256_COLOURS | BG_MAP(31) | BG_TILES(4) | BG_SLOT_PLUS_2);
    SpriteList_Create(ENGINE_SUB);
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~SPRITE_MAPPING_MASK) | SPRITE_MAPPING_1D_128K;
    NNS_G2dInitOamManagerModule();
    G2d_ReserveSpriteSlots(&gOv022_GameOver.screens[LOWER].manager, 0, 128, 1);
    VBlank_SetCallback(Ov022_VBlank);

    /* All letters arrive within 40 frames, whatever their number. */
    step = FRAMES(40) / MESSAGE_LENGTH_AT(gSave.language);
    for (i = 0; i < MESSAGE_LETTERS; i++) {
        if (MESSAGE_LETTERS_AT(gSave.language)[i] == SPACE) {
            game->growLengths[i] = 0;
        } else {
            game->growLengths[i] = FRAMES(30);
        }
        game->arrivals[i] = step * i + FRAMES(140);
    }
    return 1;
}
