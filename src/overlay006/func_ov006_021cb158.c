extern void *func_0201d710(void *self);
extern void func_02094688(const void *src, void *dst, unsigned int size);

typedef struct TileContext {
    void *handles[5];
    int width;
    int pad[12];
    unsigned char *pixels;
    int color;
} TileContext;

int func_ov006_021cb158(TileContext *ctx, int slot, int tile, int x, int y) {
    unsigned char (*src)[4];
    unsigned char *dst;
    int index;
    int xx;
    int yy;
    int row, col;

    index = ctx->width * (y / 8) + x / 8;
    xx = x % 8;
    yy = y % 8;
    dst = ctx->pixels + index * 32;
    src = (unsigned char (*)[4])func_0201d710(ctx->handles[slot]) + tile * 8;
    for (row = 0; row < 8; row++) {
        int dy = yy + row;
        int ry = dy % 8;
        for (col = 0; col < 8; col++) {
            int dx = xx + col;
            unsigned char *d = dst + (dy >= 8 ? ctx->width * 32 : 0) + (dx >= 8 ? 32 : 0) + ry * 4;
            int offset = (dx % 8) / 2;
            unsigned char value = d[offset];
            unsigned char color;
            if (col % 2 == 0) color = src[row][col / 2] & 15;
            else color = (src[row][col / 2] & 240) >> 4;
            if (color != 0) {
                if (color == 15) color = ctx->color;
                if (dx % 2 == 0) {
                    value &= 0xf0;
                    value |= color;
                } else {
                    value &= 0x0f;
                    value |= color << 4;
                }
                func_02094688(&value, d + offset, 1);
            }
        }
    }
    return 1;
}
