#include "../game/object3d.h"

extern void Task_InvokeLocked(void *block);

int Object3d_DiscardPaletteBackup(Object3d *object) {
    if (object->paletteBackup) {
        Task_InvokeLocked(object->paletteBackup);
        object->paletteBackup = 0;
    }
    object->adjustedPalette = 0;
    object->paletteAdjusted = 0;
    return 1;
}
