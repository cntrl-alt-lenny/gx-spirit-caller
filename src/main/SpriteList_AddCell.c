#include <nitro/mi.h>

typedef struct { int f0; int f4; short next; short f0a; } Node;
extern Node *SpriteList_Add(int which, int slot_i);
extern int Layer_GetSpriteLayer(int x);
extern int Layer_GetSpriteMapping(int sel);
extern int NNS_G2dMakeCellToOams(void *out, unsigned int count, void *src, void *matrix, void *offset, int index, int mode);
extern unsigned int data_02191e38[][2];
typedef struct { unsigned int tile:10; unsigned int priority:2; unsigned int palette:4; unsigned int rest:16; } Attr;
typedef struct { unsigned int low:10; unsigned int mode:2; unsigned int mosaic:1; unsigned int rest:19; } Attr0;
Node *SpriteList_AddCell(int which, void *src, void *offset, int index, int mode, void *matrix, int slot, int priority, void *tile, void *palette, int objmode, int mosaic) {
    int shift;
    int baseTile;
    Node *result;
    int count;
    int i;
    int pal;
    shift = Layer_GetSpriteMapping(Layer_GetSpriteLayer(which)) + 5;
    baseTile = (int)tile;
    if ((int)palette >= 0x200) pal = (int)palette >> 9;
    else pal = (int)palette >> 5;
    count = NNS_G2dMakeCellToOams(data_02191e38, 0x20, src, matrix, offset, index, mode);
    for (i = 0; i < count; i++) {
        result = SpriteList_Add(which, slot);
        MIi_CpuCopy16((int)data_02191e38[count-i-1], (int)result, 6);
        ((Attr *)&result->f4)->tile += baseTile >> shift;
        ((Attr *)&result->f4)->palette += pal;
        ((Attr *)&result->f4)->priority = priority;
        ((Attr0 *)&result->f0)->mosaic = mosaic;
        ((Attr0 *)&result->f0)->mode = objmode;
    }
    return result;
}
