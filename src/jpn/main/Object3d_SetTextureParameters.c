#include "../game/object3d.h"

typedef enum {
    OPAQUE, TRANSPARENT
} ColourZero;

extern int Object3d_EncodeTextureWidth(int pixels);
extern int Object3d_EncodeTextureHeight(int pixels);
extern int Object3d_GetTextureRepeatMask(int sMode, int tMode);
extern int Object3d_GetTextureFlipMask(int sMode, int tMode);

static inline ColourZero colourZero(ModelTexture *texture) {
    if (texture->opaque) {
        return OPAQUE;
    }
    return TRANSPARENT;
}

void Object3d_SetTextureParameters(Object3d *object, ModelTexture *texture, ModelMaterial *material,
    int texgen, unsigned int address) {
    int sizeS, sizeT, repeat, flip;
    ColourZero transparent;

    if (object == 0) {
        return;
    }
    if (texture == 0) {
        *(volatile unsigned int *)0x040004a8 = 0;
        return;
    }
    transparent = colourZero(texture);
    if (object->transparentZero) {
        transparent = TRANSPARENT;
    }
    flip = Object3d_GetTextureFlipMask(material->wrapS, material->wrapT);
    repeat = Object3d_GetTextureRepeatMask(material->wrapS, material->wrapT);
    sizeT = Object3d_EncodeTextureHeight(texture->height);
    sizeS = Object3d_EncodeTextureWidth(texture->width);
    *(volatile unsigned int *)0x040004a8 = (address >> 3) | (texture->format << 26) |
        (texgen << 30) | (sizeS << 20) | (sizeT << 23) | (repeat << 16) | (flip << 18) |
        (transparent << 29);
    if (texgen != 2 && texgen != 3) {
        return;
    }
    {
        int y = (texture->height >> 1) << 4;
        int x = (texture->width >> 1) << 4;

        *(volatile unsigned int *)0x04000488 = (unsigned short)(short)x |
            ((unsigned short)(short)y << 16);
    }
}
