#include "../game/text.h"
#include <nitro/os_format.h>

extern char *gFontLoadPathFormats[2];
extern int File_LoadTo(const char *path, void *dst, int unused);

/* Place missing sheets consecutively, aligning each start to a word. */
void Text_LoadFontsTo(int mask, char *dst, int unused) {
    char path[32];
    int font, column;

    for (font = 0; font < FONT_COUNT; font++) {
        if ((mask >> font) & 1) {
            for (column = 0; column < 2; column++) {
                int format = 0;
                if (font >= FONT_MONO_FIRST) {
                    format = 1;
                }
                if (gTextFontSheets[font][column] == 0) {
                    int length;
                    OS_SPrintf(path, gFontLoadPathFormats[format], gFontFileNames[font][column]);
                    length = File_LoadTo(path, dst, unused);
                    gTextFontSheets[font][column] = dst;
                    dst = (char *)(((unsigned int)dst + length + 3) & ~3U);
                }
            }
        }
    }
}
