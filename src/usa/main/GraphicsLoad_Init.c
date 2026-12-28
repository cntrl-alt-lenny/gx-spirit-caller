#include "../game/graphics_file.h"

int GraphicsLoad_Init(GraphicsLoadRequest *load) {
    MIi_CpuClear16(0, load, sizeof(*load));
    load->width = MAP_COLUMNS;
    load->height = 32;
    return 0;
}
