#include <nitro/mi.h>

typedef struct {
    int format;
    short width;
    short height;
    int pixelOffset;
    int wc;
    int unk10;
    int w14;
    int w18;
    int w1c;
} FileTexture;

typedef struct {
    char format;
    char pad3[3];
    short width;
    short height;
    int pixels;
    int wc;
    int unk10;
    int w14;
    int address;
    int extra;
} Texture;

int Object3d_InitTextureEntries(Texture *dst, FileTexture *src, int base, unsigned int count) {
    unsigned int i;

    for (i = 0; i < count; i++) {
        Fill32(0, &dst[i], 0x20);
        dst[i].format = src[i].format;
        dst[i].width = src[i].width;
        dst[i].height = src[i].height;
        dst[i].pixels = base + src[i].pixelOffset;
        dst[i].wc = src[i].wc;
        dst[i].unk10 = base + src[i].unk10;
        dst[i].w14 = src[i].w14;
        dst[i].address = -1;
        dst[i].extra = src[i].w18;
    }
    return 1;
}
