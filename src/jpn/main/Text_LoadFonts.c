#include "../game/text.h"
#include <nitro/os_format.h>

extern char *gFontPathFormats[];

void Text_LoadFonts(int mask) {
    char path[32];
    int font;
    int column;
    int format;
    void *sheet;

    Text_FreeFonts();
    for (font = 0; font < FONT_COUNT; font++) {
        if ((mask >> font) & 1) {
            for (column = 0; column < 2; column++) {
                format = 0;
                if (font >= FONT_MONO_FIRST) {
                    format = 1;
                }
                OS_SPrintf(path, gFontPathFormats[format], gFontFileNames[font][column]);
                sheet = File_Load(path, 4, FONT_GROUP);
                if (sheet != 0) {
                    gTextFontSheets[font][column] = sheet;
                }
            }
        }
    }
}
