#include "../game/scene2d.h"

typedef struct {
    char pad00[0x18];
    u32 address;
    char pad1c[4];
} Entry;

typedef struct {
    char pad00[0x18];
    Entry *textures;
    char pad1c[0x60];
    u32 status;
    char pad80[0x1dc];
    u32 address;
    int index;
} Object;

/* Queue a texture upload when the address changes and the comparison allows it. */
int Object3d_RequestTextureMove(Object *object, int index, u32 address, int mode) {
    u32 current = object->textures[index].address;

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
    object->status |= 0x4000000;
    gSharedState.unk020 = 1;
    return 1;
}
