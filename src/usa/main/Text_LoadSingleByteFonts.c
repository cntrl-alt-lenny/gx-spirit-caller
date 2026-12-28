#include "../game/text.h"
#include <nitro/os_format.h>

extern char *gSingleByteFontPathFormats[];

/* The error screen needs only the first sheet of each selected pair. */
void Text_LoadSingleByteFonts(int mask) {
    char path[32];
    int font;
    int format;
    void *sheet;

    Text_FreeFonts();
    for (font = 0; font < FONT_COUNT; font++) {
        if ((mask >> font) & 1) {
            format = 0;
            if (font >= FONT_MONO_FIRST) {
                format = 1;
            }
            OS_SPrintf(path, gSingleByteFontPathFormats[format], gFontFileNames[font][0]);
            sheet = File_Load(path, 4, FONT_GROUP);
            if (sheet != 0) {
                gTextFontSheets[font][0] = sheet;
            }
        }
    }
}
