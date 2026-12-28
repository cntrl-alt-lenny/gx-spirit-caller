#include "../game/card_text.h"
#include <nitro/mi.h>
#include <nitro/os_format.h>

extern char *gCardIconFileNames[];
extern char gCardTextIconPathFormat[];

void CardText_LoadIconPicture(int icon) {
    GraphicsLoadRequest load;
    char path[32];

    if (gCardText.icon == icon + 22) {
        return;
    }
    gCardText.icon = icon + 22;
    if (icon != 0) {
        OS_SPrintf(path, gCardTextIconPathFormat, gCardIconFileNames[icon - 1]);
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
