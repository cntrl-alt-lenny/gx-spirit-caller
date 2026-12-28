struct Ov002ListView;
#include "../game/ov002_dialog.h"
#include "../game/scene2d.h"

#include <nitro/mi.h>
#include <runtime/stdio.h>
#include <runtime/string.h>
#include <nitro/g2.h>

typedef unsigned short u16;

extern char gOv002_HandPromptIndexFormat[];
extern char gOv002_TypeChoiceFormat[];
extern char gOv002_AttributeChoiceTextFormat[];
extern char gOv002_DisabledChoiceFormat[];
extern void Text_Draw8bppWithPalette(TextState *text, const char *string, char *tiles, int x, int y, int size);
extern void Text_DrawMixed8bppWithPalette(TextState *text, char *string, char *tiles, int x, int y,
        int size);
extern char *DialogText_Get(int index);
extern char *Card_GetTypeName(int type);
extern char *Card_GetAttributeName(int attribute);
extern int Ov002_GetListSelectionLimit(void);
extern int Ov002_GetVisibleListCardId(int index);
extern void Ov002_StripDialogColourCodes(char *destination, int text);
extern int Ov002_IsDialogChoiceEnabled(Ov002Dialog *dialog, int index);
extern int Ov002_GetDisplayedListCardId(Ov002Dialog *dialog, int index);
extern int Ov002_GetDisplayedListSelectionOrder(Ov002Dialog *dialog, int index);
extern void Ov002_DrawListCardDetails(Ov002Dialog *dialog);

/* Draws choice number index of the open prompt; in a card list (mode below 0) it moves to that card. */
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
        sprintf(text, gOv002_HandPromptIndexFormat, index);
        Text_InitArea(&gTextState, 26, 18);
        Text_DrawMixed8bppWithPalette(&gTextState, text, pixels, 104, 4, 12);
        Text_WriteMap(&gTextState, (u16 *)(map + 0x46), tile, 0);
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
        sprintf(text, gOv002_TypeChoiceFormat, Card_GetTypeName(index + 1));
        Text_InitArea(&gTextState, 26, 2);
        Text_Draw8bppWithPalette(&gTextState, text, pixels, 104 - Text_GetWidth(text, 12) / 2, 2, 12);
        Text_WriteMap(&gTextState, (u16 *)(map + 6), tile, 0);
        break;
    case PROMPT_ATTRIBUTE:
        tile = dialog->row * 26 + 0x49;
        pixels = (char *)G2S_GetBG2CharPtr() + (tile << 6);
        MIi_CpuClearFast(0, pixels, (18 - dialog->row) * 0x680);
        row = dialog->row;
        map = (char *)G2S_GetBG2ScrPtr() + ((row + 2) << 6);
        MIi_CpuClearFast(0, map, (18 - row) << 6);
        colourOrMessage = 4 - Ov002_IsDialogChoiceEnabled(dialog, index) * 3;
        sprintf(text, gOv002_AttributeChoiceTextFormat, colourOrMessage, Card_GetAttributeName(index + 1));
        Text_InitArea(&gTextState, 26, 2);
        Text_Draw8bppWithPalette(&gTextState, text, pixels, 104 - Text_GetWidth(text, 12) / 2, 2, 12);
        Text_WriteMap(&gTextState, (u16 *)(map + 6), tile, 0);
        break;
    case PROMPT_NUMBER:
        tile = dialog->row * 26 + 1;
        pixels = (char *)G2S_GetBG2CharPtr() + (tile << 6);
        MIi_CpuClearFast(0, pixels, (18 - dialog->row) * 0x680);
        row = dialog->row;
        map = (char *)G2S_GetBG2ScrPtr() + (row << 6);
        MIi_CpuClearFast(0, map, (18 - row) << 6);
        text[0] = '@';
        text[1] = '1';
        sprintf(text + 2, DialogText_Get((u16)dialog->bits), index);
        Text_InitArea(&gTextState, 26, 2);
        Text_DrawMixed8bppWithPalette(&gTextState, text, pixels, 0, 2, 12);
        Text_WriteMap(&gTextState, (u16 *)(map + 0x18), tile, 0);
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
            sprintf(text, gOv002_DisabledChoiceFormat, temp);
        } else {
            strcpy(text, DialogText_Get(colourOrMessage));
        }
        Text_InitArea(&gTextState, 24, 18);
        Text_Draw8bppWithPalette(&gTextState, text, pixels, 0, 5, 12);
        Text_WriteMap(&gTextState, (u16 *)(map + 0x88), tile, 0);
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
                /* a card that is already picked gets button 2, any other card button 1 */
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
