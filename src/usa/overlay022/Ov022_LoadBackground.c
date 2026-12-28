#include "../game/ov022_core.h"

struct GraphicsFile;
extern int GraphicsFile_GetPaletteSize(struct GraphicsFile *file);           /* the size of the palette in the file */
struct GraphicsFile;
extern unsigned short *GraphicsFile_GetPalette(struct GraphicsFile *file);         /* its colours */

/* Loads a background to a layer, and copies its colours if the caller wants them. */
void Ov022_LoadBackground(int file, int layer, int useSlot2, u16 *colours) {
    GraphicsLoadRequest load;
    void *data = File_Load(gOv022_GameOverFilePaths[file], 4, 0);

    GraphicsLoad_Init(&load);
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
    GraphicsLoad_Run(&load);

    if (colours != 0) {
        int size = GraphicsFile_GetPaletteSize(data);
        MIi_CpuCopy16(GraphicsFile_GetPalette(data), colours, size);
    }
    Task_Invoke(data);
}
