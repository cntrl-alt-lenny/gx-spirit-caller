#include "../game/ov013_core.h"

static inline void setLoad(BackgroundLoad *load, int layer, int tileOffset) {
    load->layer = layer;
    load->x = 0;
    load->y = 0;
    load->width = 32;
    load->height = 32;
    load->map = 0;
    load->tileOffset = tileOffset;
    load->paletteOffset = load->map;    /* = 0 does not match */
    load->useExtendedPalette = 1;
    load->extendedSlot = 3;
}

/* Loads the backgrounds that move slowly: Academy_Sita ("lower") for the lower screen and b_bg101
 * for the upper one. */
void Ov013_LoadBackgrounds(int unk0) {
    BackgroundLoad load;
    BackgroundPaths files;              /* the original reads both paths up front */

    func_02013980();
    files = data_ov013_021cb670.backgrounds;

    func_0201d428(&load);
    setLoad(&load, LAYER_BG1, 0);
    load.file = func_02006bf0(files.paths[0], 4, 0);
    func_0201e564(&load);
    Task_Invoke(load.file);

    func_0201d428(&load);
    setLoad(&load, LAYER_DB_BG1, 0x2000);
    load.file = func_02006bf0(files.paths[1], 4, 0);
    func_0201e564(&load);
    Task_Invoke(load.file);
}
