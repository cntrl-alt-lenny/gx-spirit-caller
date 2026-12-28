/* A glyph of a full-width font. When the font is not in memory it is read from its file, and
 * the last 32 glyphs read are kept by code and size. */
#include <nitro/fs.h>
#include <nitro/os_cache.h>

#include "../game/text.h"

/* Codes are Shift_JIS: 188 glyphs to a lead byte. */
#define GLYPHS_PER_LEAD_BYTE 0xbc
#define FIRST_KANJI 0x889f
#define CACHED_GLYPHS 32

extern const char *gFullWidthFontPaths[];     /* the file of each full-width font */
/* An open file of game/file_system.h, which cannot be included here. */
typedef struct FsFile { int unk00[18]; } FsFile;
extern int File_Read(FsFile *file, void *dst, int length);

/* Members of gTextSettings which the original addresses by their own symbols. */
extern u16 gTextCachedGlyphCodes[];             /* glyphCode */
extern char *gTextFullWidthFontSheets[][2];        /* [font][0] is fonts[font][1], the full width */
extern u8 gTextSettings_Glyphs[][0x80];        /* glyphs */
extern u8 gTextCachedGlyphSizes[];              /* glyphSize */

/* size: 8, 10, 12, 14 or 16 pixels. The game has no font file of 16 pixels to read glyphs from. */
u8 *Text_GetFullWidthGlyph(int code, int size) {
    int glyphBytes = size * size / 2;
    int index, offset, font;
    int i;
    u8 *glyph;
    FsFile file;

    if (code >= FIRST_KANJI) {
        u8 lead = (u16)code >> 8;
        int gap = lead >= 0xe0U ? 0x40 : 0;     /* lead bytes go on at 0xe0 after 0x9f */

        index = ((lead & 0xff) - 0x88 - gap) * GLYPHS_PER_LEAD_BYTE + ((u8)code + 0x170) -
            ((u8)code >> 7);
    } else {
        index = ((u8)((u16)code >> 8) - 0x81) * GLYPHS_PER_LEAD_BYTE + ((u8)code - 0x40) -
            ((u8)code >> 7);
    }
    offset = glyphBytes * index;
    font = size / 2 - 4;
    if (gTextFullWidthFontSheets[font][0] == 0) {
        for (i = 0; i < CACHED_GLYPHS; i++) {
            if (code == gTextCachedGlyphCodes[i] && gTextCachedGlyphSizes[i] == size) {
                return gTextSettings_Glyphs[i];
            }
        }
        i = gTextSettings.nextGlyph;
        gTextSettings.nextGlyph = (i + 1) % CACHED_GLYPHS;
        gTextCachedGlyphCodes[i] = code;
        gTextCachedGlyphSizes[i] = size;
        FS_InitFile(&file);
        FS_OpenFile(&file, gFullWidthFontPaths[font]);
        FS_SeekFile(&file, offset, 0);
        glyph = gTextSettings_Glyphs[i];
        DC_FlushRange(glyph, 0x80);
        File_Read(&file, glyph, glyphBytes);
        FS_CloseFile(&file);
        return glyph;
    }
    return (u8 *)(offset + (u32)gTextFullWidthFontSheets[font][0]);
}
