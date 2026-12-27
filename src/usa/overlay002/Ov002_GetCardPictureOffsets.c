#include "../game/ov002_view.h"
#include "../game/ov002_field.h"

extern char data_ov002_022d1830[];
extern char data_ov002_022d1330[];
extern short data_ov002_022ccbcc[][3];

int Ov002_GetCardPictureOffsets(void *effects, int *pictureOffset, int *paletteOffset) {
    Ov002Selection selected;
    int column;
    char *base = data_ov002_022d1330;

    selected.raw = *(unsigned short *)(data_ov002_022d1830 + 0x90);
    if (selected.location.area == HAND) {
        column = (selected.location.index - *(int *)(base + selected.location.player * 0xcc +
                0x488)) % 3;
    } else {
        column = data_ov002_022ccbcc[selected.location.area][0];
    }
    switch (column) {
    case 0:
    default:
        *pictureOffset = 0x17000;
        *paletteOffset = 0;
        break;
    case 1:
        *pictureOffset = 0x16000;
        *paletteOffset = 0x1500;
        break;
    case 2:
        *pictureOffset = 0x15000;
        *paletteOffset = 0xeb00;
        break;
    }
    return 1;
}
