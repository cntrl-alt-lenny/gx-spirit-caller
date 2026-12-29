#ifndef GAME_TEXT_H_
#define GAME_TEXT_H_

#include "scene2d.h"

/* gTextState is the default area, 0x14 bytes into gTextSettings. The draw routines
 * copy the two palette indices here when they switch to an area's own colours. */
typedef struct {
    int halfWidth;
    u32 shadow, colour;
    int nextGlyph, drawingShadow;
    TextState area;
    u16 glyphCode[32];              /* 0x48, full-width glyphs read on demand */
    char *fonts[9][2];              /* 0x88, half and full width for each size */
    u8 glyphs[32][0x80];
    u8 glyphSize[32];
} TextSettings;
extern TextSettings gTextSettings;

#define TEXT_INSTANT 255
#define TEXT_SPACE_WIDTH 0x01000000

typedef void (*DrawGlyph)(TextState *text, int code, char *tiles, int x, int y, int size);
extern void Text_Layout(TextState *text, const char *string, char *tiles, int x, int y, int size,
    DrawGlyph draw);
extern void Text_SetPadding(TextState *text, u32 right, u32 bottom);
extern void Text_SetSpaceWidth(TextState *text, int width);
extern void Text_DrawGlyph(TextState *text, int code, char *tiles, int x, int y, int size);
/* The empty callback ignores its third argument, which the library declares as a word. */
extern void Text_SkipGlyph(int *unused, int code, int dst, int x, int y, int size);
extern void Text_DrawOwn(TextState *text, char *string, char *tiles, int x, int y, int size);

/* These symbols address the font table inside gTextSettings directly. */
#define FONT_GROUP 2
#define FONT_COUNT 9
#define FONT_MONO_FIRST 5
#define FONT_HEADER_SIZE 0x80
extern char *gTextFontSheets[FONT_COUNT][2];
extern char *const gFontFileNames[FONT_COUNT][2];

#endif /* GAME_TEXT_H_ */
