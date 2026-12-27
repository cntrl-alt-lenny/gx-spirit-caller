#include "game/ov002_dialog.h"

#include <nitro/mi.h>
#include <runtime/stdio.h>
#include <runtime/string.h>
#include <nitro/g2.h>

typedef unsigned int u32;
typedef unsigned short u16;
typedef struct {
    u32 a, b;
    u8 pad8[0x14];
    struct { u32 low8 : 8; u32 : 24; };
    u8 pad20[4];
    struct { u32 : 17; u32 mid4 : 4; u32 : 11; };
} state_t;
typedef struct { u32 f_0, f_4; } Dims02001e94;
typedef struct { char pad[0x24]; u32 f24; } Arg_02005188;
typedef struct { char pad[0x24]; u32 f24; } Arg_020051cc;

extern state_t gTextState;
extern char data_ov002_022cbcc8[];
extern char data_ov002_022cbcd0[];
extern char data_ov002_022cbcd8[];
extern char data_ov002_022cbce0[];
extern void Text_InitArea(state_t *text, int width, int height);
extern void Text_WriteMap(Dims02001e94 *text, u16 *map, int firstTile, int palette);
extern void Text_Draw8bppWithPalette(Arg_02005188 *text, char *string, char *tiles, int a3, int a4,
        int size);
extern void Text_DrawMixed8bppWithPalette(Arg_020051cc *text, char *string, char *tiles, int a3,
        int a4, int size);
extern int Text_GetWidth(char *string, int size);
extern char *DialogText_Get(int index);
extern char *Card_GetTypeName(int type);
extern char *Card_GetAttributeName(int attribute);
extern int Ov002_GetListSelectionLimit(void);
extern int Ov002_GetVisibleListCardId(int index);
extern void Ov002_StripDialogColourCodes(char *destination, int text);
extern int Ov002_IsDialogChoiceEnabled(Ov002Dialog *dialog, int index);
extern int Ov002_GetDisplayedListCardId(Ov002Dialog *dialog, int index);
extern int Ov002_GetDisplayedListSelectionOrder(Ov002Dialog *dialog, int index);
extern void Ov002_DrawListCardDetails(Ov002Dialog *list);

void Ov002_DrawDialogChoice(Ov002Dialog *dialog, int index) {
    char text[128];
    char temp[128];
    int tile;
    char *pixels;
    char *map;
    int row;
    int colourOrMessage;

    switch (dialog->mode) {
    case PROMPT_HAND:
        tile = dialog->row * 26 + 1;
        pixels = (char *)G2S_GetBG2CharPtr() + (tile << 6);
        MIi_CpuClearFast(0, pixels, (18 - dialog->row) * 0x680);
        row = dialog->row;
        map = (char *)G2S_GetBG2ScrPtr() + (row << 6);
        MIi_CpuClearFast(0, map, (18 - row) << 6);
        sprintf(text, data_ov002_022cbcc8, index);
        Text_InitArea(&gTextState, 26, 18);
        Text_DrawMixed8bppWithPalette((Arg_020051cc *)&gTextState, text, pixels, 104, 4, 12);
        Text_WriteMap((Dims02001e94 *)&gTextState, (u16 *)(map + 0x46), tile, 0);
        ((u16 *)map)[0x2e] = 0x2281;
        ((u16 *)map)[0x2f] = 0x2282;
        ((u16 *)map)[0x4e] = 0x2283;
        ((u16 *)map)[0x4f] = 0x2284;
        break;
    case PROMPT_TYPE:
        tile = dialog->row * 26 + 0xb9;
        pixels = (char *)G2S_GetBG2CharPtr() + (tile << 6);
        MIi_CpuClearFast(0, pixels, (18 - dialog->row) * 0x680);
        row = dialog->row;
        map = (char *)G2S_GetBG2ScrPtr() + ((row + 4) << 6);
        MIi_CpuClearFast(0, map, (18 - row) << 6);
        sprintf(text, data_ov002_022cbcd0, Card_GetTypeName(index + 1));
        Text_InitArea(&gTextState, 26, 2);
        Text_Draw8bppWithPalette((Arg_02005188 *)&gTextState, text, pixels, 104 -
                Text_GetWidth(text, 12) / 2, 2, 12);
        Text_WriteMap((Dims02001e94 *)&gTextState, (u16 *)(map + 6), tile, 0);
        break;
    case PROMPT_ATTRIBUTE:
        tile = dialog->row * 26 + 0x49;
        pixels = (char *)G2S_GetBG2CharPtr() + (tile << 6);
        MIi_CpuClearFast(0, pixels, (18 - dialog->row) * 0x680);
        row = dialog->row;
        map = (char *)G2S_GetBG2ScrPtr() + ((row + 2) << 6);
        MIi_CpuClearFast(0, map, (18 - row) << 6);
        colourOrMessage = 4 - Ov002_IsDialogChoiceEnabled(dialog, index) * 3;
        sprintf(text, data_ov002_022cbcd8, colourOrMessage, Card_GetAttributeName(index + 1));
        Text_InitArea(&gTextState, 26, 2);
        Text_Draw8bppWithPalette((Arg_02005188 *)&gTextState, text, pixels, 104 -
                Text_GetWidth(text, 12) / 2, 2, 12);
        Text_WriteMap((Dims02001e94 *)&gTextState, (u16 *)(map + 6), tile, 0);
        break;
    case PROMPT_NUMBER:
        tile = dialog->row * 26 + 1;
        pixels = (char *)G2S_GetBG2CharPtr() + (tile << 6);
        MIi_CpuClearFast(0, pixels, (18 - dialog->row) * 0x680);
        row = dialog->row;
        map = (char *)G2S_GetBG2ScrPtr() + (row << 6);
        MIi_CpuClearFast(0, map, (18 - row) << 6);
        text[0] = 0x40;
        text[1] = 0x31;
        sprintf(text + 2, DialogText_Get((u16)dialog->bits), index);
        Text_InitArea(&gTextState, 26, 2);
        Text_DrawMixed8bppWithPalette((Arg_020051cc *)&gTextState, text, pixels, 0, 2, 12);
        Text_WriteMap((Dims02001e94 *)&gTextState, (u16 *)(map + 0x18), tile, 0);
        break;
    case PROMPT_OPTIONS:
        tile = dialog->row * 26 + 1;
        pixels = (char *)G2S_GetBG2CharPtr() + (tile << 6);
        MIi_CpuClearFast(0, pixels, (18 - dialog->row) * 0x680);
        row = dialog->row;
        map = (char *)G2S_GetBG2ScrPtr() + (row << 6);
        MIi_CpuClearFast(0, map, (18 - row) << 6);
        colourOrMessage = Ov002_GetVisibleListCardId(index);
        if (colourOrMessage == 0) {
            return;
        }
        if (Ov002_IsDialogChoiceEnabled(dialog, index) == 0) {
            Ov002_StripDialogColourCodes(temp, (int)DialogText_Get(colourOrMessage));
            sprintf(text, data_ov002_022cbce0, temp);
        } else {
            strcpy(text, DialogText_Get(colourOrMessage));
        }
        Text_InitArea(&gTextState, 24, 18);
        Text_Draw8bppWithPalette((Arg_02005188 *)&gTextState, text, pixels, 0, 5, 12);
        Text_WriteMap((Dims02001e94 *)&gTextState, (u16 *)(map + 0x88), tile, 0);
        break;
    default:
        if (dialog->mode < 0) {
            dialog->choice = Ov002_GetDisplayedListCardId(dialog, index);
            if (dialog->choice == 0) {
                dialog->choice = 1;
            }
            dialog->index = index;
            if (index < dialog->scroll) {
                dialog->scroll = index;
                dialog->bar.top = index;
                Ov002_DrawListCardDetails(dialog);
            } else if (index >= dialog->scroll + DIALOG_VISIBLE_CARDS) {
                dialog->scroll = index - (DIALOG_VISIBLE_CARDS - 1);
                dialog->bar.top = index - (DIALOG_VISIBLE_CARDS - 1);
                Ov002_DrawListCardDetails(dialog);
            }
            if (Ov002_GetListSelectionLimit() > 1 || -dialog->mode == 0x48) {
                if (Ov002_GetDisplayedListSelectionOrder(dialog, dialog->index) > 0) {
                    dialog->buttons[1].active = 0;
                    dialog->buttons[1].pressTicks = 0;
                    dialog->buttons[2].active = 1;
                    dialog->buttons[2].pressTicks = 0;
                } else {
                    dialog->buttons[1].active = 1;
                    dialog->buttons[1].pressTicks = 0;
                    dialog->buttons[2].active = 0;
                    dialog->buttons[2].pressTicks = 0;
                }
            }
        }
        break;
    case PROMPT_DIE:
        break;
    }
}
