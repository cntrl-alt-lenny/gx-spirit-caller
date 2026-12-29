#ifndef GAME_GLYPH_DATA_H_
#define GAME_GLYPH_DATA_H_

#include "game/types.h"

/* Glyph sheets per size: [0] half width, [1] full width. */
extern u32 gTextGlyphSheets8[];    /*  8 pixels */
extern u32 gTextOwnGlyphs10[];    /* 10 pixels */
extern u32 gOwnGlyphSheets12[];    /* 12 pixels */
extern u32 gOwnGlyphSheets16[];    /* 16 pixels */
/* Members of gTextSettings which the original addresses by their own symbols. */
extern unsigned short gTextCachedGlyphCodes[];    /* glyphCode */
extern char *gTextFullWidthFontSheets[][2];    /* [font][0] is fonts[font][1], the full width */
extern unsigned char gTextSettings_Glyphs[][0x80];    /* glyphs */
extern unsigned char gTextCachedGlyphSizes[];    /* glyphSize */
extern char gTextHalfWidthFontPathFormat[16];
extern char gMonoFontLc08Path[20];
extern char gFontFileNameLC08[8];

#endif /* GAME_GLYPH_DATA_H_ */
