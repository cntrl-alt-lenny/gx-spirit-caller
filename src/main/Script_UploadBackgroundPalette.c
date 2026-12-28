#include <nitro/gx_load.h>
#include <nitro/os_cache.h>

typedef struct {
    char pad0[0x74];
    unsigned int w74;
    char pad78[0x84 - 0x78];
    unsigned int w84;
    char pad88[0xa4 - 0x88];
    int wa4;
    char pada8[0xd4 - 0xa8];
    short hd4;
    char padd6[0xde - 0xd6];
    unsigned short b0 : 1;
    unsigned short b1 : 1;
    unsigned short b2 : 1;
} Obj;

extern void GX_BeginLoadBGExtPltt(void);
extern void GX_LoadBGExtPltt(const void *src, int offset, int size);
extern void GX_EndLoadBGExtPltt(void);
extern void Vram_BeginSubBgPaletteLoad(void);
extern void Vram_EndSubBgPaletteLoad(void);

int Script_UploadBackgroundPalette(Obj *object, void *colours, int offset, int size) {
    int extended;

    if (object->b2) {
        extended = object->w84 & 1;
        if (extended) {
            offset += ((int)(object->wa4 << 15) >> 29) << 13;
        }
    } else {
        extended = object->w74 & 1;
    }
    DC_FlushRange(colours, size);
    switch (object->hd4) {
    case 0:
    case 1:
    case 2:
    case 3:
        if (extended) {
            GX_BeginLoadBGExtPltt();
            GX_LoadBGExtPltt(colours, offset, size);
            GX_EndLoadBGExtPltt();
        } else {
            GX_LoadBGPltt(colours, offset, size);
        }
        break;
    case 4:
    case 5:
    case 6:
    case 7:
        if (extended) {
            Vram_BeginSubBgPaletteLoad();
            GXS_LoadBGExtPltt(colours, offset, size);
            Vram_EndSubBgPaletteLoad();
        } else {
            GXS_LoadBGPltt(colours, offset, size);
        }
        break;
    }
    return 1;
}
