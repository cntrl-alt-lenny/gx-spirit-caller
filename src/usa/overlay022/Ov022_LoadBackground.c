#include "../game/ov022_core.h"

extern int func_0201d680(void *file);           /* the size of the palette in the file */
extern void *func_0201d70c(void *file);         /* its colours */

/* Loads a background to a layer, and copies its colours if the caller wants them. */
void Ov022_LoadBackground(int file, int layer, int useSlot2, u16 *colours) {
    BackgroundLoad load;
    void *data = func_02006bf0(data_ov022_021ab8c0[file], 4, 0);

    func_0201d428(&load);
    load.layer = (u16)layer;
    switch (layer) {
    case LAYER_BG0:
    case LAYER_DB_BG0:
        load.extendedSlot = useSlot2 == 0 ? 0 : 2;
        break;
    case LAYER_BG1:
    case LAYER_DB_BG1:
        load.extendedSlot = useSlot2 == 0 ? 1 : 3;
        break;
    case LAYER_BG2:
    case LAYER_DB_BG2:
        load.extendedSlot = 2;
        break;
    case LAYER_BG3:
    case LAYER_DB_BG3:
        load.extendedSlot = 3;
        break;
    }
    load.file = data;
    load.useExtendedPalette = 1;
    func_0201e564(&load);

    if (colours != 0) {
        int size = func_0201d680(data);
        MIi_CpuCopy16(func_0201d70c(data), colours, size);
    }
    Task_Invoke(data);
}
