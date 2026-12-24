#include <nitro/mi.h>

typedef struct {
    unsigned int a, b;
    unsigned char _pad8[0x14];
    struct { unsigned int low8:8; unsigned int:24; };
    unsigned char _pad20[4];
    struct { unsigned int:17; unsigned int mid4:4; unsigned int:11; };
} state_t;
typedef struct {
    int f0, f4, f8, fc, f10;
    char pad[0x54];
    int f68;
} Context;
typedef struct { int f0; unsigned int mode:3; unsigned int:29; } Flags;
extern Context gCardText;
extern state_t gTextState;
extern Flags gSave;
extern int Layer_GetTiles(int sel);
extern int Layer_GetMap(int sel);
extern void Text_InitArea(state_t *p, int a, int b);
extern int *Card_GetRubyName(int a);
extern int Card_GetName(int a0);
extern void Text_DrawWithRuby(signed char *p, int a, int x, int y, int spacing);
extern void Text_DrawWithOutline(int a0, char *a1, int a2, int a3, int a4, int a5);
void CardText_DrawName(void) {
    unsigned short tiles[3][32];
    int base;
    int n;
    int y;
    int x;
    base = Layer_GetTiles(gCardText.f68);
    MIi_CpuClearFast(0, (void *)Layer_GetMap(gCardText.f68), 0xc0);
    MIi_CpuClearFast(0, (void *)(base + 0x220), 0x1800);
    Text_InitArea(&gTextState, 0x40, 3);
    if (gSave.mode == 0) {
        Text_DrawWithRuby((signed char *)Card_GetRubyName(gCardText.f4), base + 0x220, 1, 1, 12);
    } else {
        Text_DrawWithOutline((int)&gTextState, (char *)Card_GetName(gCardText.f4), base + 0x220, 1, 6, 12);
    }
    gCardText.f8 = (*(int *)((char *)&gTextState + 8) + 6) & ~7;
    n = 0;
    if (gCardText.f8 <= gCardText.fc) {
        n = ((gCardText.fc - gCardText.f8) / 8) / 2;
    }
    for (y = 0; y < 3; y++) {
        for (x = 0; x < 32; x++) {
            unsigned short tile;
            if (x < n) tile = 0;
            else tile = 17 + y * 64 + (x - n);
            tiles[y][x] = tile;
        }
    }
    MIi_CpuCopyFast((int *)tiles, (int *)Layer_GetMap(gCardText.f68), 0xc0);
    gCardText.f10 = 0;
}
