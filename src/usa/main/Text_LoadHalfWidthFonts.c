#include "../game/text.h"
#include "../game/memory.h"
#include <nitro/fs.h>
#include <nitro/mi.h>
#include <nitro/os_format.h>

extern char data_020c3d44[];
extern char data_020c3d54[];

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
            OS_SPrintf(path, data_020c3d44, data_020b45ec[font][0]);
            data_02102c24[font][0] = File_Load(path, 4, FONT_GROUP);
        }
    }
    if (gTextSettings.fonts[FONT_MONO_FIRST][1] != 0) {
        return;
    }
    gTextSettings.fonts[FONT_MONO_FIRST][1] = Task_PostLocked(0x1000, 4, FONT_GROUP);
    sheet = File_Load(data_020c3d54, 4, FONT_GROUP);
    MIi_CpuCopyFast(sheet, gTextSettings.fonts[FONT_MONO_FIRST][1], 0x1000);
    Task_InvokeLocked(sheet);
}
