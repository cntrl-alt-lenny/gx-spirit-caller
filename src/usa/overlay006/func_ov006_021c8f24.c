typedef struct { int key, val, pad; } Ent;
typedef struct { char pad0[0x14]; int n; Ent ents[1]; } Obj;
typedef struct {
    Obj *resource;
    char pad04[0x60];
    unsigned int flags[4];
    int mode, columns, rows;
    char pad80[8];
    int left, top;
    char pad90[0x1c];
    short values[35];
} State;
extern int func_0202160c(Obj *o, int key, int idx);
extern void func_0202165c(void *p, int index, int value);
extern int func_ov006_021c9b48(int *base, int x, int y);
int func_ov006_021c8f24(State *base) {
    int flags;
    int i;
    int x, y, tile;
    int col, row, columns;
    void *h;
    for (i = 0; i < 35; i++) {
        columns = base->columns;
        if (i < columns * base->rows) {
            col = i % columns;
            row = i / columns;
            x = base->left + 9 + col * 20;
            y = base->top + 9 + row * 20;
            tile = func_ov006_021c9b48((int *)base, col, row);
            if (tile >= 0) {
                flags = 0x8c1;
                switch (base->mode) {
                case 22: case 24: case 25: case 26: case 27: case 28: case 29:
                    if (base->values[i] < 0) flags |= 4;
                    break;
                }
                if (base->flags[i / 32] & (1 << (i % 32))) flags |= 4;
            } else {
                tile = 0;
                flags = 0;
            }
        } else {
            x = 0;
            y = 0;
            flags = 0;
        }
        h = (void *)func_0202160c(base->resource, 5, i + 1);
        func_0202165c(h, 2, i);
        func_0202165c(h, 3, x);
        func_0202165c(h, 4, y);
        func_0202165c(h, 17, 1);
        func_0202165c(h, 18, 1);
        func_0202165c(h, 12, 0);
        func_0202165c(h, 13, tile);
        func_0202165c(h, 0, flags);
    }
    return 1;
}




