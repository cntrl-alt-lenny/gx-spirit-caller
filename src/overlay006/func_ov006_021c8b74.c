typedef unsigned short u16;
typedef struct { char pad[0x38]; u16 *tiles; int base; int palette; char pad44[0x34]; int width; int height; } Obj;
extern void *func_0208e1ac(void);
extern void func_02094504(int value, void *dest, unsigned int size);

int func_ov006_021c8b74(Obj *obj) {
    int y, col, row;
    long x, colFirst;
    int rowFirst;
    long colLast;
    int rowLast;
    int outX, outY;
    u16 tile;
    func_02094504(0, func_0208e1ac(), 0x800);
    *(u16 *)func_0208e1ac() = obj->base | (obj->palette << 12);
    for (row = 0; row < obj->height; row++) {
        if (row < obj->height - 1) {
            if (row % 2 == 0) { rowFirst = 1; rowLast = 3; }
            else { rowFirst = 4; rowLast = 5; }
        } else {
            if (obj->height % 2 != 0) { rowFirst = 6; rowLast = 8; }
            else { rowFirst = 21; rowLast = 23; }
        }
        for (col = 0; col < obj->width; col++) {
            if (col < obj->width - 1) {
                if (col % 2 == 0) { colFirst = 1; colLast = 3; }
                else { colFirst = 4; colLast = 5; }
            } else {
                if (obj->width % 2 != 0) { colFirst = 6; colLast = 8; }
                else { colFirst = 21; colLast = 23; }
            }
            for (y = rowFirst; y <= rowLast; y++) {
                x = colFirst;
                if (x <= colLast) {
                    outY = (row * 5 + 1) / 2 + 1 + (y - rowFirst);
                    do {
                        tile = obj->tiles[y * 24 + x];
                        if (obj->width == 1 && x == colFirst) tile = ((u16 (*)[24])obj->tiles)[y][1];
                        outX = (col * 5 + 1) / 2 + 1;
                        outX += x - colFirst;
                        ((u16 (*)[32])func_0208e1ac())[outY][outX] = (obj->base + tile) | (obj->palette << 12);
                        if (row == 0 && y == rowFirst) {
                            tile = obj->tiles[x];
                            ((u16 *)func_0208e1ac())[outX] = (obj->base + tile) | (obj->palette << 12);
                        }
                        if (col == 0 && x == colFirst) {
                            tile = ((u16 (*)[24])obj->tiles)[y][0];
                            ((u16 (*)[32])func_0208e1ac())[outY][0] = (obj->base + tile) | (obj->palette << 12);
                        }
                        x++;
                    } while (x <= colLast);
                }
            }
        }
    }
    return 1;
}
