#include "../game/card_text.h"
#include <nitro/os_format.h>

extern short gCardGenrePictureNumbers[];
extern char gEffectPicturePathFormat[];

void CardText_LoadEffectPicture(int slot, int genre) {
    char path[32];
    GraphicsLoadRequest load;
    short picture = gCardGenrePictureNumbers[genre];

    OS_SPrintf(path, gEffectPicturePathFormat, picture);
    GraphicsLoad_Init(&load);
    load.file = File_Load(path, 4, 0);
    load.layer = gCardText.foreground;
    load.map = -1;
    load.tileOffset = ((slot << 2) + 0x10f) << 5;
    load.paletteOffset = (slot + 6) << 5;
    GraphicsLoad_Run(&load);
    Task_Invoke(load.file);
}
