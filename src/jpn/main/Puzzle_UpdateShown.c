#include <nitro/mi.h>
#include "../game/save_io.h"

extern void Puzzle_ListShown(int *shown);

int Puzzle_UpdateShown(void) {
    Save *save = &gSave;
    int shown[2];
    int changed = 0;
    int i;

    Puzzle_ListShown(shown);
    for (i = 0; i < 2; i++) {
        if ((shown[i] ^ save->puzzlesShown[i]) != 0) {
            changed = 1;
            break;
        }
    }
    Copy32(shown, save->puzzlesShown, sizeof(shown));
    return changed;
}
