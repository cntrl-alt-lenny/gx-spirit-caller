#include "game/ov002_card_info.h"
#include <nitro/g2.h>
#include <nitro/mi.h>

typedef struct {
    unsigned int a, b;
    unsigned char _pad8[0x14];
    struct { unsigned int low8:8; unsigned int :24; };
    unsigned char _pad20[4];
    struct { unsigned int :17; unsigned int mid4:4; unsigned int :11; };
} state_t;
typedef union {
    unsigned int word;
    struct { unsigned int lo:17, f_a:4, f_b:4, hi:7; } b;
} bitfield_24_t;
typedef struct { char _pad0[0x24]; bitfield_24_t f_24; } obj_t;
typedef struct { char pad[0x24]; unsigned int f24; } Arg_02005188;

extern void Text_InitArea(state_t *text, int width, int height);
extern void Text_SetOwnColours(obj_t *text, unsigned int colour, unsigned int shadow);
extern char *Card_GetName(int id);
extern void Text_Draw8bppWithPalette(Arg_02005188 *text, char *string, char *tiles, int a3, int a4,
        int size);
extern unsigned int gTextState[];
extern struct { int f0; unsigned int :3; unsigned int mode:2; unsigned int :27; } gSave;

void Ov002_DrawCardInfoName(Ov002CardInfo *info, unsigned int packedName) {
    int row;
    unsigned short colour;
    char *base;
    unsigned short *dest;
    int y, x, tile;
    int offset, firstTile;

    row = (int)gSave.mode / 2 ? 22 : 0;
    if (packedName && packedName != info->name) {
        colour = (unsigned short)(packedName >> 16);
        info->name = packedName;
        packedName = (unsigned short)packedName;
        base = Vram_GetBankBaseCD();
        Text_InitArea((state_t *)gTextState, 62, 2);
        MIi_CpuClearFast(0, base + 64, 0x1f00);
        Text_SetOwnColours((obj_t *)gTextState, 15 - colour, 0);
        Text_Draw8bppWithPalette((Arg_02005188 *)gTextState, Card_GetName(packedName), base + 64, 1, 3,
                12);
        dest = (unsigned short *)((char *)G2S_GetBG0ScrPtr() + row * 64);
        tile = 1;
        for (y = 0; y < 2; y++) {
            for (x = 0; x < 32; x++) {
                *dest++= tile++;
            }
            tile += 30;
        }
        info->nameTiles = (gTextState[2] + 7) / 8;
        info->firstTile = 0;
        info->scrollTicks = 0;
    } else if (packedName) {
        unsigned short *dest;
        int y, x, tile;
        info->scrollTicks = (info->scrollTicks + 1) % (info->nameTiles * 8 + 96);
        offset = info->scrollTicks / 8 - info->availableTiles;
        firstTile = info->nameTiles - info->availableTiles;
        if (offset <= firstTile) {
            firstTile = offset;
        }
        if (firstTile <= 0) {
            firstTile = 0;
        }
        if (info->firstTile == firstTile) {
            return;
        }
        info->firstTile = firstTile;
        dest = (unsigned short *)((char *)G2S_GetBG0ScrPtr() + row * 64);
        tile = firstTile + 1;
        for (y = 0; y < 2; y++) {
            for (x = 0; x < 32; x++) {
                *dest++= tile++;
            }
            tile += 30;
        }
    } else {
        info->name = 0;
        MIi_CpuClearFast(0, (char *)G2S_GetBG0ScrPtr() + row * 64, 0x80);
    }
}
