#include "game/ov002_dialog.h"
#include <nitro/mi.h>
#include <nitro/g2.h>

typedef unsigned int u32;
typedef struct {
    unsigned int a,b;
    unsigned char pad8[0x14];
    struct { unsigned int low8:8; unsigned int:24; };
    unsigned char pad20[4];
    struct { unsigned int:17; unsigned int mid4:4; unsigned int:11; };
} state_t;
typedef struct { unsigned int f_0, f_4; } Dims02001e94;
typedef struct { char pad[0x24]; unsigned int f24; } Arg_02005188;
extern state_t gTextState;
extern void Text_InitArea(state_t *text, int width, int height);
extern void Text_WriteMap(Dims02001e94 *text, unsigned short *map, int firstTile, int palette);
extern void Text_DrawWithOutline(state_t *text, char *string, char *tiles, int a3, int a4,
        int size);
extern void Text_Draw8bppWithPalette(Arg_02005188 *text, char *string, char *tiles, int a3, int a4,
        int size);
extern char *DialogText_Get(int index);

void Ov002_DrawDialogText(Ov002Dialog *self, u32 text) {
    char *base = G2S_GetBG2CharPtr();

    ((u32 *)&gTextState)[3] = 0;
    if (text != 0) {
        if ((unsigned short)(text >> 16) == 0) {
            text = (u32)DialogText_Get(text);
        }
        if (self->mode < 0) {
            Text_InitArea(&gTextState, 26, 2);
            MIi_CpuClearFast(0, base + 0x40, 0x680);
            Text_DrawWithOutline(&gTextState, (char *)text, base + 0x40, 4, 1, 0xc);
            Text_WriteMap((Dims02001e94 *)&gTextState,
                    (unsigned short *)((char *)G2S_GetBG2ScrPtr() + 0x46), 2, 0);
        } else {
            Text_InitArea(&gTextState, 26, 18);
            MIi_CpuClearFast(0, base + 0x40, 0x7500);
            Text_Draw8bppWithPalette((Arg_02005188 *)&gTextState, (char *)text, base + 0x40, 0, 0, 0xc);
            Text_WriteMap((Dims02001e94 *)&gTextState,
                    (unsigned short *)((char *)G2S_GetBG2ScrPtr() + 0x46), 1, 0);
        }
    }
    self->row = ((((u32 *)&gTextState)[3] + 0x14) >> 3) + 1;
}
