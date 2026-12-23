typedef struct { int x, y; } Point;
typedef struct { int pad; unsigned int unused : 3; unsigned int flags : 2; unsigned int rest : 27; } State;
extern State data_02104e6c;
extern int data_ov002_022cd65c[];
extern int data_ov002_022ca2a8[];
extern int data_ov002_022ca2a0[];
extern int data_ov002_022ca298[];
extern Point data_ov002_022ca2b0[];
void func_ov002_0229e930(Point *out, int side, int type) {
    Point p;
    unsigned int flags;
    switch (type) {
    case 10:
        p.x = data_ov002_022ca2a8[(side == (data_ov002_022cd65c[1] ^ 1)) ^ 1];
        p.y = data_ov002_022ca2a0[side == (data_ov002_022cd65c[1] ^ 1)] + data_ov002_022ca298[side == (data_ov002_022cd65c[1] ^ 1)];
        break;
    case 12:
        p.x = data_ov002_022ca2a8[(side == (data_ov002_022cd65c[1] ^ 1)) ^ 1];
        p.y = data_ov002_022ca2a0[side == (data_ov002_022cd65c[1] ^ 1)];
        break;
    case 13:
        p.x = data_ov002_022ca2a8[side == (data_ov002_022cd65c[1] ^ 1)];
        p.y = data_ov002_022ca2a0[side == (data_ov002_022cd65c[1] ^ 1)];
        break;
    case 14:
        p.x = data_ov002_022ca2a8[side == (data_ov002_022cd65c[1] ^ 1)];
        p.y = data_ov002_022ca2a0[side == (data_ov002_022cd65c[1] ^ 1)] + data_ov002_022ca298[side == (data_ov002_022cd65c[1] ^ 1)];
        break;
    case 15: {
        type = side == (data_ov002_022cd65c[1] ^ 1);
        Point *entry = &data_ov002_022ca2b0[type];
        p.x = entry->x;
        p.y = entry->y;
        break;
    }
    }
    flags = data_02104e6c.flags;
    if (flags & 1) p.x -= 24;
    if (flags & 2) p.y -= 16;
    *out = p;
}




