#include "../game/scene2d.h"

typedef struct {
    char pad00[8];
    u32 address;
} Entry;

typedef struct {
    char pad00[0x1c];
    Entry *palettes;
    char pad20[0x5c];
    u32 status;
    char pad80[0x1e4];
    u32 address;
    int index;
} Object;

/* Queue a palette upload when the address changes and the comparison allows it. */
int Object3d_RequestPaletteMove(Object *object, int index, u32 address, int mode) {
    u32 current = object->palettes[index].address;

    if (current == address) {
        return 1;
    }
    if (mode == 1) {
        if (current < address) {
            return 1;
        }
    } else if (mode == 2) {
        if (current > address) {
            return 1;
        }
    }
    object->address = address;
    object->index = index;
    object->status |= 0x8000000;
    gSharedState.unk020 = 1;
    return 1;
}
