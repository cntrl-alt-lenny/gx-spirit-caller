#include "game/ov002_card_info.h"
#include <nitro/g2.h>
#include <nitro/mi.h>

typedef struct {
    unsigned int a,b;
    unsigned char pad8[0x14];
    struct { unsigned int low8:8; unsigned int:24; };
    unsigned char pad20[4];
    struct { unsigned int:17; unsigned int mid4:4; unsigned int:11; };
} state_t;
typedef struct { char pad[0x24]; unsigned int f24; } Arg_02005188;
extern void Text_InitArea(state_t *text, int width, int height);
extern void Text_Draw8bppWithPalette(Arg_02005188 *text, char *string, char *tiles, int a3, int a4,
        int size);
extern char *DialogText_Get(int index);
extern int Ov002_GetPileCount(int player, int area);
extern unsigned char gTextState[];
extern struct { int f0; unsigned int :3; unsigned int mode:2; unsigned int :27; } gSave;
extern struct { int f0; int localPlayer; } data_ov002_022cd65c;
typedef struct { unsigned short player:1; unsigned short area:5; unsigned short :10; } Input;

void Ov002_DrawPileInfo(Ov002CardInfo *info, Input *input) {
    int band;
    int index;
    int opposing;
    int player, area;
    unsigned short key;
    char *base;
    unsigned short *dest;
    int y, x, tile;

    band = (int)gSave.mode / 2 ? 22 : 0;
    player = input->player;
    area = input->area;
    opposing = (data_ov002_022cd65c.localPlayer ^ 1) == player;
    index = opposing + (area - 12) * 2;
    key = (unsigned char)(index + 10) | ((unsigned char)Ov002_GetPileCount(player, area) << 8);
    if (info->name == -key) {
        return;
    }
    info->name = -key;
    base = Vram_GetBankBaseCD();
    Text_InitArea((state_t *)gTextState, 62, 2);
    MIi_CpuClearFast(0, base + 64, 0x1f00);
    Text_Draw8bppWithPalette((Arg_02005188 *)gTextState, DialogText_Get(index + 0x246), base + 64,
            1, 3, 12);
    dest = (unsigned short *)((char *)G2S_GetBG0ScrPtr() + band * 64);
    tile = 1;
    for (y = 0; y < 2; y++) {
        for (x = 0; x < 32; x++) {
            *dest++ = tile++;
        }
        tile += 30;
    }
    info->nameTiles = 0;
    info->firstTile = 0;
    info->scrollTicks = 0;
}
