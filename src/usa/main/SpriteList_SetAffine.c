#include "../game/sprite_list.h"

/* Each group of four sprites holds one matrix, with eight fraction bits. */
Sprite *SpriteList_SetAffine(int engine, int index, int scaleX, int scaleY, int angle,
    int *matrix) {
    Sprite *sprites = SpriteList_GetAffine(engine, index);

    SpriteList_MakeMatrix(scaleX, scaleY, angle, matrix);
    sprites[0].affine = (short)(matrix[0] >> 4);
    sprites[1].affine = (short)(matrix[1] >> 4);
    sprites[2].affine = (short)(matrix[2] >> 4);
    sprites[3].affine = (short)(matrix[3] >> 4);
    return sprites;
}
