typedef struct { int f0; int f4; short next; short f0a; } Node;
extern Node *func_02005dac(int which, int slot_i);
extern int func_0201e928(int x);
extern int func_0201d5e8(int sel);
extern int NNS_G2dMakeCellToOams(void *out, unsigned int count, void *src, void *matrix, void *offset, int index, int mode);
extern void func_020944a4(int unused0, int unused1, int unused2);
extern unsigned int data_02191e38[][2];
typedef struct { unsigned int tile:10; unsigned int priority:2; unsigned int palette:4; unsigned int rest:16; } Attr;
typedef struct { unsigned int low:10; unsigned int mode:2; unsigned int mosaic:1; unsigned int rest:19; } Attr0;
Node *func_0201e964(int which, void *src, void *offset, int index, int mode, void *matrix, int slot, int priority, void *tile, void *palette, int objmode, int mosaic) {
    int shift;
    int baseTile;
    Node *result;
    int count;
    int i;
    int pal;
    shift = func_0201d5e8(func_0201e928(which)) + 5;
    baseTile = (int)tile;
    if ((int)palette >= 0x200) pal = (int)palette >> 9;
    else pal = (int)palette >> 5;
    count = NNS_G2dMakeCellToOams(data_02191e38, 0x20, src, matrix, offset, index, mode);
    for (i = 0; i < count; i++) {
        result = func_02005dac(which, slot);
        func_020944a4((int)data_02191e38[count-i-1], (int)result, 6);
        ((Attr *)&result->f4)->tile += baseTile >> shift;
        ((Attr *)&result->f4)->palette += pal;
        ((Attr *)&result->f4)->priority = priority;
        ((Attr0 *)&result->f0)->mosaic = mosaic;
        ((Attr0 *)&result->f0)->mode = objmode;
    }
    return result;
}
