/* Encode a texture dimension as the number of doublings from eight pixels. */
#include "../game/object_model.h"

int Object3d_EncodeTextureHeight(int pixels) {
    if (pixels == 0x008) {
        return 0;
    }
    if (pixels == 0x010) {
        return 1;
    }
    if (pixels == 0x020) {
        return 2;
    }
    if (pixels == 0x040) {
        return 3;
    }
    if (pixels == 0x080) {
        return 4;
    }
    if (pixels == 0x100) {
        return 5;
    }
    if (pixels == 0x200) {
        return 6;
    }
    return 7;
}
