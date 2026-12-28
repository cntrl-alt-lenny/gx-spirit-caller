#include "../game/ov002_dialog.h"
#include "../game/ov002_dialog_text.h"
#include "../game/scene2d.h"

/* Bytes: tile 2 for a title, of 32 bytes a tile, and tile 1 for a text, of 64. */
#define TEXT_TILES_OFFSET 0x40
#define TEXT_WIDTH 26                   /* tiles */
#define TEXT_MAP_OFFSET 0x46            /* bytes into the screen: row 1, column 3 */

extern void Text_Draw8bppWithPalette(TextState *text, const char *string, char *tiles, int x, int y,
        int size);

/* Draws the text of a dialogue, given as a number or an address, and stores in `row` the first row
 * to use below it. A card list (mode below 0) has a title of two tile rows. */
void Ov002_DrawDialogText(Ov002Dialog *self, u32 text) {
    char *base = G2S_GetBG2CharPtr();

    gTextState.y = 0;
    if (text != 0) {
        if ((unsigned short)(text >> 16) == 0) {
            text = (u32)DialogText_Get(text);
        }
        if (self->mode < 0) {
            Text_InitArea(&gTextState, TEXT_WIDTH, 2);
            MIi_CpuClearFast(0, base + TEXT_TILES_OFFSET, 0x680);
            Text_DrawWithOutline(&gTextState, (char *)text, base + TEXT_TILES_OFFSET, 4, 1, 0xc);
            Text_WriteMap(&gTextState,
                    (unsigned short *)((char *)G2S_GetBG2ScrPtr() + TEXT_MAP_OFFSET), 2, 0);
        } else {
            Text_InitArea(&gTextState, TEXT_WIDTH, 18);
            MIi_CpuClearFast(0, base + TEXT_TILES_OFFSET, 0x7500);
            Text_Draw8bppWithPalette(&gTextState, (char *)text, base + TEXT_TILES_OFFSET, 0, 0,
                    0xc);
            Text_WriteMap(&gTextState,
                    (unsigned short *)((char *)G2S_GetBG2ScrPtr() + TEXT_MAP_OFFSET), 1, 0);
        }
    }
    self->row = (((u32)gTextState.y + 0x14) >> 3) + 1;
}
