/* Draws the text of a label into its tiles and shows it. */
#include <nitro/mi.h>

#include "../game/ov000_story.h"

void Ov000_DrawLabel(Label *label) {
    char *tiles;
    int width, height;

    tiles = Ov000_GetLabelTiles(label);
    Ov000_GetLabelSize(label, &width, &height);
    label->changed = 0;
    Text_InitArea(&gTextState, width, height);
    Text_SetWidthModeForLanguage(gSave.language);
    Text_SetColours(label->colour, label->shadow);
    MIi_CpuClearFast(0, tiles, width * height * TILE_SIZE);
    label->draw(&gTextState, label->text, tiles, 1, 1, label->size);
    Ov000_ShowLabel(label, 1);
}
