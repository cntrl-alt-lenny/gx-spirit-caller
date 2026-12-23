typedef struct {
    unsigned int attr;
    unsigned short tile;
} Sprite;
typedef struct {
    int f0;
    int f4;
    short next;
    short f0a;
} Node;

extern Node *func_02005d90(int which, int slot_i);
extern void func_020943b0(void *src, void *dst, int n);

void func_ov019_021b2948(int x, int y, int tile, int palette, int width) {
    Sprite sprite;
    int count = width / 32;
    int i;
    for (i = 0; i < count; i++) {
        sprite.attr = (y & 0xff) | 0x80004000 | ((x & 0x1ff) << 16);
        sprite.tile = tile | 0x800 | (palette << 12);
        func_020943b0(&sprite, func_02005d90(2, 0), 6);
        x += 32;
        tile += 2;
    }
}
