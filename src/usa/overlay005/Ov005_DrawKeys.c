#include "../game/ov005_local.h"

extern void Text_DrawGlyph(TextState *text, int code, char *tiles, int x, int y, int size);

#define KEY_TILES 0x1e80            /* in the memory of the sprites */
#define KEY_SIZE (4 * TILE_SIZE)
static inline char *getSpriteTiles(u32 offset) {
    return (char *)SUB_OBJ_TILES + offset;
}

/* Draws all letters of a page as sprites of 16 by 16 pixels, and counts the rows. */
int Ov005_DrawKeys(Keyboard *keyboard, u32 page) {
    const u8 *letters = (const u8 *)Ov005_GetPageLetters(keyboard, page);
    char *tiles = getSpriteTiles(KEY_TILES);

    MIi_CpuClearFast(0, tiles, KANJI_PAGE_KEYS * KEY_SIZE);
    Text_InitArea(&gTextState, 2, 2);
    if (gSave.language == LANGUAGE_JAPANESE) {
        u32 i;

        keyboard->rows = (u32)Runtime_GetStringLength((const char *)letters) / 2 / KEY_COLUMNS;
        if ((u32)Runtime_GetStringLength((const char *)letters) / 2 % KEY_COLUMNS != 0) {
            keyboard->rows++;
        }
        for (i = 0; i < (u32)Runtime_GetStringLength((const char *)letters) / 2; i++) {
            Text_DrawGlyph(&gTextState, LETTER_AT(letters + i * 2), tiles + i * KEY_SIZE, 2, 2,
                12);
        }
    } else {
        u32 j;

        keyboard->rows = (u32)Runtime_GetStringLength((const char *)letters) / KEY_COLUMNS;
        if ((u32)Runtime_GetStringLength((const char *)letters) % KEY_COLUMNS != 0) {
            keyboard->rows++;
        }
        for (j = 0; j < (u32)Runtime_GetStringLength((const char *)letters); j++) {
            int letter = letters[j];

            Text_DrawGlyph(&gTextState, letters[j], tiles + j * KEY_SIZE,
                (16 - Text_GetWidth((char *)&letter, 14)) / 2, 1, 14);
        }
    }
    return 1;
}
