#include "ov004_wifi.h"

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

extern const MapPath gOv004_PathJb3ListBackNsc;           /* "char/jb3ListBack.nsc.l" */
extern const PalettePath gOv004_PathYbBgStep2Ncl;       /* "char/ybBgStep2.ncl.l" */
extern const LitPalettePath gOv004_PathYbBgStep21Ncl;    /* "char/ybBgStep21.ncl.l" */
extern const char gOv004_PathYbObjKbNcl3[];            /* "char/ybObjKb.ncl.l" */
extern const char gOv004_PathJbBgStep2Ncg[];            /* "char/jbBgStep2.ncg.l" */
extern const char gOv004_PathJbBgStep21Ncg[];            /* "char/jbBgStep21.ncg.l" */
extern const char gOv004_PathJb3ListNsc[];            /* "char/jb3List.nsc.l" */

/* Upload to the bottom display: characters of the fourth background, and its
 * screen. */
extern void GX_LoadBG3Char(const void *src, unsigned int offset, u32 size);

static inline void *LoadFile(const char *path) {
    const char *name = Ov004_GetLanguagePath(path);

    return Ov004_LoadFile(name, 0, 4);
}

/* Loads the pictures of the screen with a connection's settings. */
void Ov004_LoadSlotSettings(void) {
    MapPath map = gOv004_PathJb3ListBackNsc;
    PalettePath palette = gOv004_PathYbBgStep2Ncl;
    LitPalettePath litPalette = gOv004_PathYbBgStep21Ncl;

    REG_BG2CNT = REG_BG2CNT & (BGCNT_PRIORITY | BGCNT_MOSAIC) | 14 << BGCNT_SCREEN_SHIFT |
                 6 << BGCNT_CHARS_SHIFT;
    Ov004_LoadGraphics(gOv004_PathYbObjKbNcl3, GX_LoadOBJPltt);
    Ov004_LoadGraphics(gOv004_PathJbBgStep2Ncg, GX_LoadBG3Char);
    Ov004_LoadGraphics(gOv004_PathJbBgStep21Ncg, GX_LoadBG2Char);
    Ov004_LoadGraphics(palette.path, GX_LoadBGPltt);
    Ov004_LoadGraphics(gOv004_PathJb3ListNsc, GX_LoadBG3Scr);
    gOv004_SlotSettings->map = LoadFile(map.path);
    Ov004_CreateMap(gOv004_SlotSettings->map);
    Ov004_MarkMapDirty();
    gOv004_SlotSettings->palettes[0] = LoadFile(palette.path);
    gOv004_SlotSettings->palettes[1] = LoadFile(litPalette.path);
    SET_PRIORITY(REG_DB_BG0CNT, 3);
    SET_PRIORITY(REG_DB_BG1CNT, 3);
    SET_PRIORITY(REG_BG0CNT, 3);
    SET_PRIORITY(REG_BG1CNT, 2);
    SET_PRIORITY(REG_BG2CNT, 3);
    SET_PRIORITY(REG_BG3CNT, 2);
}
