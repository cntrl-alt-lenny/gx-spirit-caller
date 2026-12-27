typedef struct {
    signed char b0;
    char pad1[3];
    short w4;
    short w6;
    char pad8[0x14];
    int f1c;
} Src;

typedef struct {
    char pad[0x49];
    signed char a;
    signed char b;
} Aux;

typedef struct {
    char pad[0x60];
    unsigned int pad0 : 10;
    unsigned int flag : 1;
    unsigned int rest : 21;
} Obj;

typedef enum {
    OPAQUE, TRANSPARENT
} ColourZero;

extern int Object3d_EncodeTextureWidth(int pixels);
extern int Object3d_EncodeTextureHeight(int pixels);
extern int Object3d_GetTextureRepeatMask(int sMode, int tMode);
extern int Object3d_GetTextureFlipMask(int sMode, int tMode);

static inline ColourZero colourZero(Src *s) {
    if (s->f1c) {
        return OPAQUE;
    }
    return TRANSPARENT;
}

void Object3d_SetTextureParameters(Obj *obj, Src *s, Aux *t, int mode, unsigned int addr) {
    int sizeS, sizeT, repeat, flip;
    ColourZero transparent;

    if (obj == 0) {
        return;
    }
    if (s == 0) {
        *(volatile unsigned int *)0x040004a8 = 0;
        return;
    }
    transparent = colourZero(s);
    if (obj->flag) {
        transparent = TRANSPARENT;
    }
    flip = Object3d_GetTextureFlipMask(t->a, t->b);
    repeat = Object3d_GetTextureRepeatMask(t->a, t->b);
    sizeT = Object3d_EncodeTextureHeight(s->w6);
    sizeS = Object3d_EncodeTextureWidth(s->w4);
    *(volatile unsigned int *)0x040004a8 = (addr >> 3) | (s->b0 << 26) | (mode << 30) | (sizeS <<
        20) | (sizeT << 23) | (repeat << 16) | (flip << 18) | (transparent << 29);
    if (mode != 2 && mode != 3) {
        return;
    }
    {
        int y = (s->w6 >> 1) << 4;
        int x = (s->w4 >> 1) << 4;

        *(volatile unsigned int *)0x04000488 = (unsigned short)(short)x |
            ((unsigned short)(short)y << 16);
    }
}
