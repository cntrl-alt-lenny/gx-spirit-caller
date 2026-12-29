/* Each 32 by 32 section of the map occupies 0x800 bytes. */
#include "../game/graphics_file.h"
#include "../game/scene2d.h"

int GraphicsLoad_GetMapBlockOffset(GraphicsLoadRequest *load, int x, int y) {
    int offset = 0;

    if (load->width > 32 && load->height > 32) {
        if (x >= 32 && y >= 32) {
            offset = 0x1800;
        } else if (x >= 32) {
            offset = 0x800;
        } else if (y >= 32) {
            offset = 0x1000;
        }
    } else if (load->width > 32) {
        if (x >= 32) {
            offset = 0x800;
        }
    } else if (load->height > 32) {
        if (y >= 32) {
            offset = 0x800;
        }
    }
    return offset;
}
