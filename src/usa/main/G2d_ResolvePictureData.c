#include "../game/cell_animation.h"
#include "game/picture_data.h"

void G2d_ResolvePictureData(void *picture) {
    ((PictureData *)picture)->offset += (int)picture;
}
