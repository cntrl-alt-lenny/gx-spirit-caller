#include "../game/card_text.h"
#include <nitro/mi.h>
#include <nitro/os_format.h>

extern char *data_020be8b8[];
extern char data_020c6c18[];

void CardText_LoadIconPicture(int icon) {
    BackgroundLoad load;
    char path[32];

    if (gCardText.icon == icon + 22) {
        return;
    }
    gCardText.icon = icon + 22;
    if (icon != 0) {
        OS_SPrintf(path, data_020c6c18, data_020be8b8[icon - 1]);
        GraphicsLoad_Init(&load);
        load.file = File_Load(path, 4, 0);
        load.layer = gCardText.foreground;
        load.map = -1;
        load.tileOffset = 0x2160;
        load.paletteOffset = 0x60;
        GraphicsLoad_Run(&load);
        Task_Invoke(load.file);
    } else {
        MIi_CpuClearFast(0, (char *)Layer_GetTiles(gCardText.foreground) + 0x2160, 0x80);
    }
}
