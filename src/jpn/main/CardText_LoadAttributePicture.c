#include "../game/file_names.h"

#include "../game/card_text.h"
#include <nitro/mi.h>
#include <nitro/os_format.h>

extern char gCardAttributePicturePathFormat[];

void CardText_LoadAttributePicture(int attribute) {
    char path[32];
    GraphicsLoadRequest load;

    if (gCardText.attribute == attribute) {
        return;
    }
    gCardText.attribute = attribute;
    if (attribute != 0) {
        OS_SPrintf(path, gCardAttributePicturePathFormat, gAttributeFileNames[attribute - 1]);
        GraphicsLoad_Init(&load);
        load.file = File_Load(path, 4, 0);
        load.layer = gCardText.foreground;
        load.map = -1;
        load.tileOffset = 0x20e0;
        load.paletteOffset = 0x40;
        GraphicsLoad_Run(&load);
        Memory_Free(load.file);
        return;
    }
    MIi_CpuClearFast(0, (char *)Layer_GetTiles(gCardText.foreground) + 0xe0 + 0x2000, 0x80);
}
