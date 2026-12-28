#include <nitro/mi.h>
#include "../game/save_io.h"

extern void Puzzle_ListShown(u32 *shown);

int Puzzle_UpdateShown(void) {
    Save *save = &gSave;
    u32 shown[2];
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
