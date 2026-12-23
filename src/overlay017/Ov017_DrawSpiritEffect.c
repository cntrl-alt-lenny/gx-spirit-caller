#include "game/ov017_core.h"

/* Draws what the spirit under the cursor does. */
void Ov017_DrawSpiritEffect(ChoiceList *list) {
    char *text;

    /* A little more than the text has. */
    MIi_CpuClearFast(0, G2_GetBG1CharPtr() + EFFECT_TILE * TILE_SIZE, 0x12c0);
    func_02001d0c(&data_02102c90, EFFECT_COLUMNS, EFFECT_ROWS);
    text = func_0202c0c0((list->choices + list->cursor)[list->top] + TEXT_SPIRIT_EFFECTS);
    func_02004f58(&data_02102c90, text, G2_GetBG1CharPtr() + EFFECT_TILE * TILE_SIZE, 1, 2, 12);
}
