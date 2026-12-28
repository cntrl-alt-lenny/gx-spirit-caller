#include "../game/ov002_buttons.h"

extern void Ov002_LoadActionButtonTiles(struct Ov002ButtonPanel *unused, int slot, int action);

int Ov002_AcquireActionButtonTiles(Ov002ButtonPanel *menu, int action) {
    int i, oldest;

    for (i = oldest = 0; i < 3; i++) {
        if (menu->keys[i] == action) {
            menu->ages[i] = 0;
            return (i << 11) + 0x80 + 0x4000;
        }
    }
    for (i = 0; i < 3; i++) {
        if (menu->ages[i] > menu->ages[oldest]) {
            oldest = i;
        }
    }
    Ov002_LoadActionButtonTiles(menu, oldest, action);
    menu->keys[oldest] = action;
    menu->ages[oldest] = 0;
    return (oldest << 11) + 0x80 + 0x4000;
}
