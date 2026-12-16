typedef struct {
    int x, y;
    unsigned char pad[8];
    unsigned offset;
    int f14, which;
    unsigned enabled : 1;
    unsigned dirty : 1;
    unsigned flags : 22;
    unsigned slot : 6;
    unsigned reserved : 2;
    unsigned palette : 4;
    unsigned colours : 8;
    unsigned mode : 2;
} State;

typedef struct {
    union {
        unsigned attributes;
        struct {
            unsigned y : 8;
            unsigned affine : 2;
            unsigned mode : 2;
            unsigned mosaic : 1;
            unsigned colour : 1;
            unsigned shape : 2;
            unsigned x : 9;
            unsigned transform : 5;
            unsigned size : 2;
            };
        };
    unsigned tile : 10;
    unsigned priority : 2;
    unsigned palette : 4;
    unsigned extra : 16;
} Sprite;

typedef struct {
    int f0, f4;
    short next, f0a;
} Node;

extern void func_ov000_021b3474(State *state);
extern void func_ov000_021b342c(const State *state, unsigned *width, unsigned *height);
/* The wrapper forwards which in r0 to func_0201e928. */
extern int func_0201e954(int which);
extern Node *func_02005dac(int which, int slot_i);
extern void func_0209448c(int value, int dest, int size);

void func_ov000_021b3544(State *state) {
    int width, height;
    int baseShift;
    unsigned offset;
    int shift;
    int row, col;
    Sprite *sprite;

    if (state->dirty)
        func_ov000_021b3474(state);
    if (!state->enabled)
        return;
    shift = func_0201e954(state->which);
    baseShift = shift + 5;
    offset = state->offset;
    func_ov000_021b342c(state, (unsigned *)&width, (unsigned *)&height);
    for (row = 0; row < height; row++) {
        for (col = 0; col < (width >> 2); col++) {
            sprite = (Sprite *)func_02005dac(state->which, state->slot);
            func_0209448c(0, (int)sprite, 8);
            sprite->x = (state->x >> 12) + col * 32;
            sprite->y = (state->y >> 12) + row * 8;
            sprite->colour = 0;
            sprite->attributes |= 0x40004000;
            sprite->palette = state->palette;
            sprite->tile = (offset >> baseShift) + ((width * row + col * 4) >> shift);
            sprite->mode = state->mode;
        }
    }
}
