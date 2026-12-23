#include "ov004_wifi.h"

#define REG_BG0CNT (*(volatile u16 *)0x04000008)
#define REG_BG1CNT (*(volatile u16 *)0x0400000a)
#define REG_BG2CNT (*(volatile u16 *)0x0400000c)
#define REG_BG3CNT (*(volatile u16 *)0x0400000e)
#define REG_DB_BG0CNT (*(volatile u16 *)0x04001008)
#define REG_DB_BG1CNT (*(volatile u16 *)0x0400100a)

#define BGCNT_PRIORITY 0x3
#define BGCNT_MOSAIC 0x40
#define BGCNT_CHARS_SHIFT 2
#define BGCNT_SCREEN_SHIFT 8

#define SET_PRIORITY(reg, priority) ((reg) = (reg) & ~BGCNT_PRIORITY | (priority))

typedef struct {
    char path[23];
} MapPath;

typedef struct {
    char path[21];
} PalettePath;

typedef struct {
    char path[22];
} LitPalettePath;

extern const MapPath data_ov004_02209690;           /* "char/jb3ListBack.nsc.l" */
extern const PalettePath data_ov004_02209660;       /* "char/ybBgStep2.ncl.l" */
extern const LitPalettePath data_ov004_02209678;    /* "char/ybBgStep21.ncl.l" */
extern const char data_ov004_0220ad88[];            /* "char/ybObjKb.ncl.l" */
extern const char data_ov004_0220ad9c[];            /* "char/jbBgStep2.ncg.l" */
extern const char data_ov004_0220adb4[];            /* "char/jbBgStep21.ncg.l" */
extern const char data_ov004_0220adcc[];            /* "char/jb3List.nsc.l" */

/* Upload to the bottom display: characters of the fourth background, and its
 * screen. */
extern void GX_LoadBG3Char(const void *src, unsigned int offset, unsigned int size);

static inline void *LoadFile(const char *path) {
    const char *name = func_ov004_021e3b58(path);

    return func_ov004_021fdd74(name, 0, 4);
}

/* Loads the pictures of the screen with a connection's settings. */
void func_ov004_021f24d0(void) {
    MapPath map = data_ov004_02209690;
    PalettePath palette = data_ov004_02209660;
    LitPalettePath litPalette = data_ov004_02209678;

    REG_BG2CNT = REG_BG2CNT & (BGCNT_PRIORITY | BGCNT_MOSAIC) | 14 << BGCNT_SCREEN_SHIFT |
                 6 << BGCNT_CHARS_SHIFT;
    func_ov004_021e3b10(data_ov004_0220ad88, GX_LoadOBJPltt);
    func_ov004_021e3b10(data_ov004_0220ad9c, GX_LoadBG3Char);
    func_ov004_021e3b10(data_ov004_0220adb4, GX_LoadBG2Char);
    func_ov004_021e3b10(palette.path, GX_LoadBGPltt);
    func_ov004_021e3b10(data_ov004_0220adcc, GX_LoadBG3Scr);
    data_ov004_02293bd4->map = LoadFile(map.path);
    func_ov004_021f72b4(data_ov004_02293bd4->map);
    func_ov004_021f726c();
    data_ov004_02293bd4->palettes[0] = LoadFile(palette.path);
    data_ov004_02293bd4->palettes[1] = LoadFile(litPalette.path);
    SET_PRIORITY(REG_DB_BG0CNT, 3);
    SET_PRIORITY(REG_DB_BG1CNT, 3);
    SET_PRIORITY(REG_BG0CNT, 3);
    SET_PRIORITY(REG_BG1CNT, 2);
    SET_PRIORITY(REG_BG2CNT, 3);
    SET_PRIORITY(REG_BG3CNT, 2);
}
