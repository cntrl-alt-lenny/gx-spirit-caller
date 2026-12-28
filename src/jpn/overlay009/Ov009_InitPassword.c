#include "../game/ov009_core.h"
#include <nitro/gx.h>

/* SEQ_MA1_1 in sound_data.sdat, then _2 and _3; the number counts the sequences in use. */
#define MUSIC_MA1 15
extern int SysWork_GetPartOfDay(void);                 /* 0 to 2: which of the three */
extern void Object3d_Init(int count);           /* makes room for 3D objects */
extern int TextureVram_Init(u16 textureBanks, u16 paletteBanks, u32 compressedEnd,
        u32 compressedStart,
        u32 paletteStart);
extern void Text_LoadFontsTo(int mask, char *dst, int unused);   /* loads fonts, one bit for each */

/* The two bits of SWAP_BUFFERS, sent by Ov009_RunPassword. */
extern int gManualSort;                       /* sort transparent polygons by hand */
extern int gDepthBufferW;                       /* depth buffer with W */

static inline void setBgPriority(volatile u16 *control, int priority) {
    *control = (u16)((*control & ~BGCNT_PRIORITY) | priority);
}

static inline void setBgControl(volatile u16 *control, int size, int use256Colours, int map,
    int tiles) {
    *control = (u16)((*control & BGCNT_KEEP) | (size << 14) | (use256Colours << 7) | (map << 8)
        | (tiles << 2));
}

static inline void setPlanes(int planes) {
    REG_DISPCNT = (REG_DISPCNT & ~PLANES_MASK) | PLANES(planes);
}

static inline void setSubPlanes(int planes) {
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~PLANES_MASK) | PLANES(planes);
}

static inline void setSubSpriteMapping(int mapping) {
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~SPRITE_MAPPING_MASK) | mapping;
}

static inline void setLcdSwap(int swap) {
    REG_POWCNT1 = (u16)((REG_POWCNT1 & ~LCD_SWAP) | (swap << 15));
}

/* First step: video memory, layers, script player, fonts and texts, and the two objects. */
int Ov009_InitPassword(void) {
    if (gSharedState.creditsByPassword != 0) {
        Sound_PlayMusic(SysWork_GetPartOfDay() + MUSIC_MA1, 1, 0, -1);
        gSharedState.creditsByPassword = 0;
    }
    MIi_CpuClearFast(0xc0, (void *)0x07000000, 0x400);
    MIi_CpuClearFast(0xc0, (void *)0x07000400, 0x400);
    MIi_CpuClearFast(0, (void *)0x05000000, 0x400);
    MIi_CpuClearFast(0, (void *)0x05000400, 0x400);
    Screen_Reset();
    GX_SetBankForLCDC(VRAM_ALL_BANKS);
    MIi_CpuClearFast(0, (void *)0x06800000, 0xa4000);
    GX_DisableBankForLCDC();

    GX_SetBankForBG(VRAM_C);
    GX_SetBankForBGExtPltt(VRAM_G);
    GX_SetBankForOBJ(VRAM_E);
    GX_SetBankForTex(VRAM_A | VRAM_B);
    GX_SetBankForTexPltt(VRAM_F);
    setBgPriority(&REG_BG0CNT, 1);
    setBgPriority(&REG_BG1CNT, 0);
    setBgControl(&REG_BG1CNT, 0, 0, 29, 2);
    setBgPriority(&REG_BG2CNT, 0);
    setBgControl(&REG_BG2CNT, 0, 0, 30, 2);
    setBgControl(&REG_BG3CNT, 0, 1, 31, 0);
    setBgPriority(&REG_BG3CNT, 3);

    GX_SetBankForSubBG(VRAM_H);
    GX_SetBankForSubOBJ(VRAM_D);
    GX_SetBankForSubOBJExtPltt(VRAM_I);
    setSubSpriteMapping(SPRITE_MAPPING_1D_128K);
    Layer_SetSpriteMapping(LAYER_DB_OBJ, 2);
    setBgControl(&REG_DB_BG3CNT, 0, 1, 15, 0);
    setBgPriority(&REG_DB_BG3CNT, 3);
    setBgControl(&REG_DB_BG0CNT, 2, 0, 11, 0);
    setBgPriority(&REG_DB_BG0CNT, 0);
    setBgControl(&REG_DB_BG1CNT, 2, 0, 13, 0);
    setBgPriority(&REG_DB_BG1CNT, 1);

    setLcdSwap(1);
    GX_SetGraphicsMode(1, 0, 1);
    GXS_SetGraphicsMode(0);
    setPlanes(0);
    GX_DispOn();
    setSubPlanes(0);
    REG_DB_DISPCNT |= DISPLAY_ON;
    gManualSort = 1;
    gDepthBufferW = 0;
    SpriteList_Create(3);
    Touch_Init();

    ScriptPlayer_Init();
    ScriptPlayer_SetOption(0, 1);
    ScriptPlayer_SetObjectLimit(OBJECT_3D, 8);
    Object3d_Init(8);
    TextureVram_Init(VRAM_A | VRAM_B, VRAM_F, 0x18000, 0, 0x3000);
    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, -16);
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, -16);
    Ov009_InitKeypad(&gOv009_Keypad);
    Ov009_InitDisplay(&gOv009_Display);

    CardData_SetWork(&gOv009_GameText);
    CardData_Load(gSave.language);
    GameText_Load(gSave.language);
    Text_FreeFonts();
    Text_LoadFontsTo(0x24, gOv009_FontBuffer, 0x90000);
    Text_SetLanguage(gSave.language);
    MIi_CpuCopyFast(gTextPalette, DB_BG_PALETTE(7), PALETTE_SIZE);
    return 1;
}
