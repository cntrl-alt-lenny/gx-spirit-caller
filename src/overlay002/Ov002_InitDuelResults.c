#include "game/ov002_rewards.h"
#include <nitro/mi.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct {
    void *task;
    char pad4[8];
    int dest;
    u16 size;
    short unk12;
    u16 flags:4;
    u16 rest:12;
    char tail[18];
} Obj;

typedef struct { u8 a,b,c; } Digit;
typedef struct { u32 pad; u32 language:3; u32 rest:29; char pad8[0xa5c]; u32 options; } Flags;
extern int GraphicsLoad_Init(Obj *load);
extern void *File_Load(void *path, int alignment, int group);
extern int GraphicsLoad_Run(Obj *load);
extern void Task_Invoke(void *block);
extern void Palette_MakeGradient(unsigned short *palette, unsigned short to, unsigned short from);
extern void Text_SetLanguage(int language);
extern void Text_InitArea(void *text, int width, int height);
extern void Text_DrawWithOutline(void *text, char *string, void *tiles, int, int, int size);
extern void Text_LoadHalfWidthFonts(int mask);
extern char *GameText_Get(int id);
extern int Ov002_DrawResultLabelTiles(char *text, char *tileOffset, int size);
extern int Text_GetWidth(char *string, int size);
extern int Link_GetKind(void);
extern char data_ov002_022cc8a8[], data_ov002_022cc8c4[];
extern int gTextPalette[];
extern Digit data_ov002_022ca528[];
extern char gTextState[];
extern Flags gSave;
extern int gSharedState[];

void Ov002_InitDuelResults(Ov002Rewards *p) {
    Obj obj;
    u16 palette[16];
    char *base;
    char *dst;
    int i;
    int flag;

    GraphicsLoad_Init(&obj);
    obj.task = File_Load(data_ov002_022cc8a8, 4, 0);
    obj.flags = 9;
    obj.dest = 0xf980;
    obj.size = 0x140;
    GraphicsLoad_Run(&obj);
    Task_Invoke(obj.task);
    GraphicsLoad_Init(&obj);
    obj.task = File_Load(data_ov002_022cc8c4, 4, 0);
    obj.flags = 9;
    obj.dest = 0x10300;
    obj.size = 0x160;
    GraphicsLoad_Run(&obj);
    Task_Invoke(obj.task);
    MIi_CpuCopyFast(gTextPalette, (int *)0x050006e0, 0x20);
    Palette_MakeGradient(palette, 0x3ff, 0);
    MIi_CpuCopyFast((int *)palette, (int *)0x05000700, 0x20);
    MIi_CpuCopyFast((int *)palette, (int *)0x05000420, 0x20);
    Palette_MakeGradient(palette, 0x27e0, 0);
    MIi_CpuCopyFast((int *)palette, (int *)0x05000720, 0x20);
    MIi_CpuCopyFast((int *)palette, (int *)0x05000440, 0x20);
    Palette_MakeGradient(palette, 0, 0x3ff);
    MIi_CpuCopyFast((int *)palette, (int *)0x05000460, 0x20);
    Palette_MakeGradient(palette, 0, 0x27e0);
    MIi_CpuCopyFast((int *)palette, (int *)0x05000480, 0x20);
    base = (char *)0x06600000;
    dst = base + 0x10900;
    MIi_CpuClearFast(0, dst, 0x500);
    Text_SetLanguage(0);
    {
        Digit digit;
        Digit zero;
        i = 0;
        zero = data_ov002_022ca528[1];
        for (; i < 10; i++) {
            digit = zero;
            digit.b += i;
            Text_InitArea(gTextState, 2, 2);
            Text_DrawWithOutline(gTextState, (char *)&digit, dst + i * 0x80, 1, 2, 12);
        }
    }
    Text_LoadHalfWidthFonts(0x26);
    Text_SetLanguage(gSave.language);
    Ov002_DrawResultLabelTiles(GameText_Get(0x835), (char *)0x10500, 12);
    p->headingWidth = Text_GetWidth(GameText_Get(0x835), 12);
    if (Link_GetKind() == 2 && gSharedState[0x2eb] < 0) {
        flag = 1;
    } else {
        flag = 0;
    }
    Ov002_DrawResultLabelTiles(GameText_Get(flag + 0x6c6), (char *)0x10e00, 10);
    if ((gSave.options & 0x1f00000) >> 20) {
        Ov002_DrawResultLabelTiles(GameText_Get(0x8b6), (char *)0x11600, 10);
    }
    Ov002_DrawResultLabelTiles(GameText_Get(0x836), (char *)0x11200, 12);
}
