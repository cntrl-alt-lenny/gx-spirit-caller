#include "../game/card_text.h"
#include <nitro/os_format.h>

extern short data_020be8f4[];
extern char data_020c6c48[];

void CardText_LoadEffectPicture(int slot, int genre) {
    char path[32];
    BackgroundLoad load;
    short picture = data_020be8f4[genre];

    OS_SPrintf(path, data_020c6c48, picture);
    GraphicsLoad_Init(&load);
    load.file = File_Load(path, 4, 0);
    load.layer = gCardText.foreground;
    load.map = -1;
    load.tileOffset = ((slot << 2) + 0x10f) << 5;
    load.paletteOffset = (slot + 6) << 5;
    GraphicsLoad_Run(&load);
    Task_Invoke(load.file);
}
