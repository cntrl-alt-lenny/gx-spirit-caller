#include "ov004_wifi.h"

typedef volatile u16 vu16;
typedef volatile u32 vu32;

#define REG_DISPCNT (*(vu32 *)0x04000000)
#define REG_BG0CNT (*(vu16 *)0x04000008)
#define REG_BG1CNT (*(vu16 *)0x0400000a)
#define REG_BG2CNT (*(vu16 *)0x0400000c)
#define REG_BG3CNT (*(vu16 *)0x0400000e)
#define REG_BG0OFS (*(vu32 *)0x04000010)
#define REG_BG1OFS (*(vu32 *)0x04000014)
#define REG_BG2OFS (*(vu32 *)0x04000018)
#define REG_BG3OFS (*(vu32 *)0x0400001c)
#define REG_BLDCNT ((vu16 *)0x04000050)
#define REG_MASTER_BRIGHT ((vu16 *)0x0400006c)
#define REG_POWCNT1 (*(vu16 *)0x04000304)
#define REG_DB_DISPCNT (*(vu32 *)0x04001000)
#define REG_DB_BG0CNT (*(vu16 *)0x04001008)
#define REG_DB_BG1CNT (*(vu16 *)0x0400100a)
#define REG_DB_BG2CNT (*(vu16 *)0x0400100c)
#define REG_DB_BG3CNT (*(vu16 *)0x0400100e)
#define REG_DB_BG0OFS (*(vu32 *)0x04001010)
#define REG_DB_BG1OFS (*(vu32 *)0x04001014)
#define REG_DB_BG2OFS (*(vu32 *)0x04001018)
#define REG_DB_BG3OFS (*(vu32 *)0x0400101c)
#define REG_DB_BLDCNT ((vu16 *)0x04001050)
#define REG_DB_MASTER_BRIGHT ((vu16 *)0x0400106c)

#define OBJ_1D_32K 0x10
#define OBJ_1D_128K 0x200010
#define BGCNT_MOSAIC 0x40
#define BGCNT_PRIORITY 0x3

/* GX_DispOn/Off, banks of video memory, graphics mode, brightness, blending. */
extern int GX_VBlankIntr(int on);
extern void GX_SetBankForBG(int banks);
extern void GX_SetBankForOBJ(int banks);
extern void GX_SetBankForSubBG(int banks);
extern void GX_SetBankForSubOBJ(int banks);
extern void GX_SetGraphicsMode(u32 displayMode, u32 bgMode, u32 bg0As);
extern void GXS_SetGraphicsMode(u32 bgMode);
extern void GXx_SetMasterBrightness_(vu16 *brightnessRegister, int brightness);
extern void GX_DispOn(void);

extern void func_ov004_021ff20c(void);
extern void func_ov004_022001c0(void);
extern void func_ov004_02200420(void);
extern void func_ov004_021fe474(void);

static inline void GX_SetVisiblePlane(int planes) {
    REG_DISPCNT = REG_DISPCNT & ~0x1f00 | planes << 8;
}

static inline void GX_SetVisibleWnd(int windows) {
    REG_DISPCNT = REG_DISPCNT & ~0xe000 | windows << 13;
}

static inline void GX_SetOBJVRamModeChar(int mode) {
    REG_DISPCNT = REG_DISPCNT & ~0x300010 | mode;
}

static inline void G2_BG0Mosaic(BOOL enable) {
    if (enable) {
        REG_BG0CNT |= BGCNT_MOSAIC;
    } else {
        REG_BG0CNT &= ~BGCNT_MOSAIC;
    }
}

static inline void G2_SetBG0Offset(int x, int y) {
    REG_BG0OFS = x & 0x1ff | y << 16 & 0x1ff0000;
}

static inline void G2_SetBG0Control(int size, int colors, int screenBase, int charBase) {
    REG_BG0CNT = REG_BG0CNT & (BGCNT_PRIORITY | BGCNT_MOSAIC) | size << 14 | colors << 7 |
                    screenBase << 8 | charBase << 2;
}

static inline void G2_BG1Mosaic(BOOL enable) {
    if (enable) {
        REG_BG1CNT |= BGCNT_MOSAIC;
    } else {
        REG_BG1CNT &= ~BGCNT_MOSAIC;
    }
}

static inline void G2_SetBG1Offset(int x, int y) {
    REG_BG1OFS = x & 0x1ff | y << 16 & 0x1ff0000;
}

static inline void G2_SetBG1Control(int size, int colors, int screenBase, int charBase) {
    REG_BG1CNT = REG_BG1CNT & (BGCNT_PRIORITY | BGCNT_MOSAIC) | size << 14 | colors << 7 |
                    screenBase << 8 | charBase << 2;
}

static inline void G2_BG2Mosaic(BOOL enable) {
    if (enable) {
        REG_BG2CNT |= BGCNT_MOSAIC;
    } else {
        REG_BG2CNT &= ~BGCNT_MOSAIC;
    }
}

static inline void G2_SetBG2Offset(int x, int y) {
    REG_BG2OFS = x & 0x1ff | y << 16 & 0x1ff0000;
}

static inline void G2_SetBG2Control(int size, int colors, int screenBase, int charBase) {
    REG_BG2CNT = REG_BG2CNT & (BGCNT_PRIORITY | BGCNT_MOSAIC) | size << 14 | colors << 7 |
                    screenBase << 8 | charBase << 2;
}

static inline void G2_BG3Mosaic(BOOL enable) {
    if (enable) {
        REG_BG3CNT |= BGCNT_MOSAIC;
    } else {
        REG_BG3CNT &= ~BGCNT_MOSAIC;
    }
}

static inline void G2_SetBG3Offset(int x, int y) {
    REG_BG3OFS = x & 0x1ff | y << 16 & 0x1ff0000;
}

static inline void G2_SetBG3Control(int size, int colors, int screenBase, int charBase) {
    REG_BG3CNT = REG_BG3CNT & (BGCNT_PRIORITY | BGCNT_MOSAIC) | size << 14 | colors << 7 |
                    screenBase << 8 | charBase << 2;
}

static inline void GXS_SetVisiblePlane(int planes) {
    REG_DB_DISPCNT = REG_DB_DISPCNT & ~0x1f00 | planes << 8;
}

static inline void GXS_SetVisibleWnd(int windows) {
    REG_DB_DISPCNT = REG_DB_DISPCNT & ~0xe000 | windows << 13;
}

static inline void GXS_SetOBJVRamModeChar(int mode) {
    REG_DB_DISPCNT = REG_DB_DISPCNT & ~0x300010 | mode;
}

static inline void G2S_BG0Mosaic(BOOL enable) {
    if (enable) {
        REG_DB_BG0CNT |= BGCNT_MOSAIC;
    } else {
        REG_DB_BG0CNT &= ~BGCNT_MOSAIC;
    }
}

static inline void G2S_SetBG0Offset(int x, int y) {
    REG_DB_BG0OFS = x & 0x1ff | y << 16 & 0x1ff0000;
}

static inline void G2S_SetBG0Control(int size, int colors, int screenBase, int charBase) {
    REG_DB_BG0CNT = REG_DB_BG0CNT & (BGCNT_PRIORITY | BGCNT_MOSAIC) | size << 14 | colors << 7 |
                    screenBase << 8 | charBase << 2;
}

static inline void G2S_BG1Mosaic(BOOL enable) {
    if (enable) {
        REG_DB_BG1CNT |= BGCNT_MOSAIC;
    } else {
        REG_DB_BG1CNT &= ~BGCNT_MOSAIC;
    }
}

static inline void G2S_SetBG1Offset(int x, int y) {
    REG_DB_BG1OFS = x & 0x1ff | y << 16 & 0x1ff0000;
}

static inline void G2S_SetBG1Control(int size, int colors, int screenBase, int charBase) {
    REG_DB_BG1CNT = REG_DB_BG1CNT & (BGCNT_PRIORITY | BGCNT_MOSAIC) | size << 14 | colors << 7 |
                    screenBase << 8 | charBase << 2;
}

static inline void G2S_BG2Mosaic(BOOL enable) {
    if (enable) {
        REG_DB_BG2CNT |= BGCNT_MOSAIC;
    } else {
        REG_DB_BG2CNT &= ~BGCNT_MOSAIC;
    }
}

static inline void G2S_SetBG2Offset(int x, int y) {
    REG_DB_BG2OFS = x & 0x1ff | y << 16 & 0x1ff0000;
}

static inline void G2S_SetBG2Control(int size, int colors, int screenBase, int charBase) {
    REG_DB_BG2CNT = REG_DB_BG2CNT & (BGCNT_PRIORITY | BGCNT_MOSAIC) | size << 14 | colors << 7 |
                    screenBase << 8 | charBase << 2;
}

static inline void G2S_BG3Mosaic(BOOL enable) {
    if (enable) {
        REG_DB_BG3CNT |= BGCNT_MOSAIC;
    } else {
        REG_DB_BG3CNT &= ~BGCNT_MOSAIC;
    }
}

static inline void G2S_SetBG3Offset(int x, int y) {
    REG_DB_BG3OFS = x & 0x1ff | y << 16 & 0x1ff0000;
}

static inline void G2S_SetBG3Control(int size, int colors, int screenBase, int charBase) {
    REG_DB_BG3CNT = REG_DB_BG3CNT & (BGCNT_PRIORITY | BGCNT_MOSAIC) | size << 14 | colors << 7 |
                    screenBase << 8 | charBase << 2;
}

static inline void GX_SetBGScrOffset(int offset) {
    REG_DISPCNT = REG_DISPCNT & ~0x38000000 | offset << 27;
}

static inline void GX_SetBGCharOffset(int offset) {
    REG_DISPCNT = REG_DISPCNT & ~0x7000000 | offset << 24;
}

static inline void GX_SetDispSelect(int select) {
    REG_POWCNT1 = REG_POWCNT1 & ~0x8000 | select << 15;
}

static inline void GXS_DispOn(void) {
    REG_DB_DISPCNT |= 0x10000;
}

/* Sets up both displays for the settings program. */
void func_ov004_021e77ac(void) {
    GX_VBlankIntr(0);
    GX_SetBankForBG(1);
    GX_SetBankForOBJ(2);
    GX_SetGraphicsMode(1, 0, 0);
    GX_SetVisiblePlane(0);
    GX_SetVisibleWnd(0);
    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, 0);
    GX_SetOBJVRamModeChar(OBJ_1D_128K);
    G2_BG0Mosaic(FALSE);
    G2_BG1Mosaic(FALSE);
    G2_BG2Mosaic(FALSE);
    G2_BG3Mosaic(FALSE);
    G2_SetBG0Offset(0, 0);
    G2_SetBG1Offset(0, 0);
    G2_SetBG2Offset(0, 0);
    G2_SetBG3Offset(0, 0);
    func_0208e2f4(REG_BLDCNT, 0x3f, 0x10);
    GX_SetBankForSubBG(0x80);
    GX_SetBankForSubOBJ(0x100);
    GXS_SetGraphicsMode(0);
    GXS_SetVisiblePlane(0);
    GXS_SetVisibleWnd(0);
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, 0);
    GXS_SetOBJVRamModeChar(OBJ_1D_32K);
    G2S_BG0Mosaic(FALSE);
    G2S_BG1Mosaic(FALSE);
    G2S_BG2Mosaic(FALSE);
    G2S_BG3Mosaic(FALSE);
    G2S_SetBG0Offset(0, 0);
    G2S_SetBG1Offset(0, 0);
    G2S_SetBG2Offset(0, 0);
    G2S_SetBG3Offset(0, 0);
    func_0208e2f4(REG_DB_BLDCNT, 0x3f, 0x10);
    G2_SetBG0Control(0, 0, 12, 0);
    G2_SetBG1Control(0, 0, 13, 2);
    G2_SetBG2Control(0, 0, 14, 4);
    G2_SetBG3Control(0, 0, 15, 4);
    G2S_SetBG0Control(0, 0, 12, 0);
    G2S_SetBG1Control(0, 0, 13, 0);
    G2S_SetBG2Control(0, 0, 14, 0);
    G2S_SetBG3Control(0, 0, 15, 0);
    GX_SetBGScrOffset(0);
    GX_SetBGCharOffset(0);
    GX_SetDispSelect(0);
    func_ov004_021ff20c();
    func_ov004_022001c0();
    func_ov004_02200420();
    func_ov004_021fe474();
    GX_DispOn();
    GXS_DispOn();
    GX_VBlankIntr(1);
}
