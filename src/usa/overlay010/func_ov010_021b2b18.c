typedef struct {
    unsigned int a, b;
    unsigned char pad8[0x14];
    struct { unsigned int low8:8; unsigned int:24; };
    unsigned char pad20[4];
    struct { unsigned int:17; unsigned int mid4:4; unsigned int:11; };
} state_t;
typedef struct { short x, y, width, height; } Rect;
typedef struct { unsigned int pad; unsigned int mode:3; unsigned int:29; } Flags;
extern state_t data_02102bb0;
extern Flags data_02104e6c;
extern int func_ov010_021b2a08(int which);
extern char *func_0202c06c(int id);
extern int func_02005488(char *text, int size);
extern void func_02001cec(state_t *p, int a, int b);
extern void func_02001d48(int arg);
extern void func_02001c78(unsigned int a, unsigned int b);
extern void func_0200506c(int a0, char *a1, int a2, int a3, int a4, int a5);
extern void func_ov010_021b34e4(int which, Rect *rect, int tile, int palette);
int func_ov010_021b2b18(int kind, int which, Rect *rect, int tile, int palette) {
    char *text;
    int width;
    int size;
    int dest = func_ov010_021b2a08(which) + (tile << 5);
    width = rect->width;
    int height = rect->height;
    size = 16;
    int length;
    switch (kind) {
    case 1: text = func_0202c06c(0x28b); break;
    case 2: text = func_0202c06c(0x28c); break;
    case 3: text = func_0202c06c(0x700); break;
    default: text = func_0202c06c(0x28b); break;
    }
    for (;;) {
        switch (size) {
        default: size = 14; break;
        case 14: size = 12; break;
        case 12: size = 10; break;
        case 10: size = 8; break;
        case 8: return 0;
        }
        length = func_02005488(text, size);
        if (length + 2 <= (width << 3)) break;
    }
    func_02001cec(&data_02102bb0, width, height);
    func_02001d48(data_02104e6c.mode);
    func_02001c78(15, 1);
    func_0200506c((int)&data_02102bb0, text, dest, ((width << 3) - length) >> 1, ((height << 3) - size) >> 1, size);
    func_ov010_021b34e4(which, rect, tile, palette);
    return 1;
}



