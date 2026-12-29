#include "../game/text.h"
#include "../game/memory.h"
#include <nitro/fs.h>
#include <nitro/mi.h>
#include <nitro/os_format.h>

extern char gTextHalfWidthFontPathFormat[];
extern char gMonoFontLc08Path[];

/* The 8-pixel sheet is copied into a separate allocation in the same group. */
void Text_LoadHalfWidthFonts(int mask) {
    char path[32];
    char file[0x48];
    int font;
    void *sheet;

    Text_FreeFonts();
    for (font = 0; font < FONT_MONO_FIRST; font++) {
        if ((mask >> font) & 1) {
            FS_InitFile(file);
            OS_SPrintf(path, gTextHalfWidthFontPathFormat, gFontFileNames[font][0]);
            gTextFontSheets[font][0] = File_Load(path, 4, FONT_GROUP);
        }
    }
    if (gTextSettings.fonts[FONT_MONO_FIRST][1] != 0) {
        return;
    }
    gTextSettings.fonts[FONT_MONO_FIRST][1] = Memory_AllocForGroup(0x1000, 4, FONT_GROUP);
    sheet = File_Load(gMonoFontLc08Path, 4, FONT_GROUP);
    MIi_CpuCopyFast(sheet, gTextSettings.fonts[FONT_MONO_FIRST][1], 0x1000);
    Memory_FreeBlock(sheet);
}
