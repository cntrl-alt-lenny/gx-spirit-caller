#include "../game/object_model.h"
#include "../game/object3d.h"

int Object3d_SetPaletteOverride(Object3d *object, int index, int address) {
    int i;

    for (i = 0; i < OVERRIDE_COUNT; i++) {
        if (object->paletteOverrides[i].index < 0 || index == object->paletteOverrides[i].index) {
            break;
        }
    }
    if (i == OVERRIDE_COUNT) {
        return 0;
    }
    object->paletteOverrides[i].palette.address = address;
    object->paletteOverrides[i].index = index;
    return 1;
}
