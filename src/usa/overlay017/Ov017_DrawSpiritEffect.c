#include "../game/ov017_core.h"

/* Draws what the spirit under the cursor does. */
void Ov017_DrawSpiritEffect(ChoiceList *list) {
    char *text;

    /* A little more than the text has. */
    MIi_CpuClearFast(0, G2_GetBG1CharPtr() + EFFECT_TILE * TILE_SIZE, 0x12c0);
    Text_InitArea(&gTextState, EFFECT_COLUMNS, EFFECT_ROWS);
    text = GameText_Get((list->choices + list->cursor)[list->top] + TEXT_SPIRIT_EFFECTS);
    Text_Draw(&gTextState, text, G2_GetBG1CharPtr() + EFFECT_TILE * TILE_SIZE, 1, 2, 12);
}
