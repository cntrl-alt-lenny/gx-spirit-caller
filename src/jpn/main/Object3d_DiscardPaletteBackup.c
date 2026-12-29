#include "../game/object_model.h"
#include "../game/object3d.h"

int Object3d_DiscardPaletteBackup(Object3d *object) {
    if (object->paletteBackup) {
        Memory_FreeBlock(object->paletteBackup);
        object->paletteBackup = 0;
    }
    object->adjustedPalette = 0;
    object->paletteAdjusted = 0;
    return 1;
}
