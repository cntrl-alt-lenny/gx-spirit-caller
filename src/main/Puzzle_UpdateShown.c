#include <nitro/mi.h>

extern unsigned char gSave[];
extern void Puzzle_ListShown(int *buf);

int Puzzle_UpdateShown(void) {
    unsigned char *base = gSave;
    int buf[2];
    int changed = 0;
    int i;

    Puzzle_ListShown(buf);
    for (i = 0; i < 2; i++) {
        if ((buf[i] ^ ((int *)(base + 0x18a8))[i]) != 0) {
            changed = 1;
            break;
        }
    }
    Copy32(buf, base + 0x18a8, 8);
    return changed;
}
