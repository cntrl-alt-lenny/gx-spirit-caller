typedef struct { unsigned int attr; unsigned short tile, pad; } Sprite;
extern int func_0207ef74(void *, const void *, int);
extern int data_ov002_022cd314[];
extern int data_ov002_022cd65c[];
typedef struct { int value; int rest[13]; } PlayerField;
extern PlayerField data_ov002_022cd348[];
extern PlayerField data_ov002_022cd354[], data_ov002_022cd358[];
extern PlayerField data_ov002_022cd35c[], data_ov002_022cd360[];
extern unsigned char data_ov002_022d0e9c[];
void func_ov002_022b423c(int *p, int side) {
    Sprite s;
    int alt, player, x, i, value, compare;
    if (p[24] == 0) return;
    if (data_ov002_022cd314[2] != 0 && side != data_ov002_022cd314[0]) return;
    s.attr = 0x2000;
    s.tile = 0;
    x = side == data_ov002_022cd65c[1] ? 0x20 : 0x98;
    player = side == data_ov002_022cd314[0] ? data_ov002_022cd314[0] : 1 - data_ov002_022cd314[0];
    alt = 0;
    if (side != data_ov002_022cd314[0]) {
        if (data_ov002_022cd348[player].value != 0) alt = 1;
    }
    i = 0;
    do {
        s.attr = ((x & 0x1ff) << 16) | ((s.attr & 0xfe00ff00) | 0xb0);
        s.tile = (s.tile & ~0x3ff) | ((0x3480 + ((alt * 3 + 10 + i) << 6)) / 32);
        func_0207ef74(data_ov002_022d0e9c, &s, 1);
        x += 8;
        i++;
    } while (i < 3);
    x += 0x28;
    if (alt != 0) {
        value = data_ov002_022cd360[player].value;
        compare = data_ov002_022cd358[player].value;
    } else {
        value = data_ov002_022cd35c[player].value;
        compare = data_ov002_022cd354[player].value;
    }
    player = value;
    if (player > compare) alt = 0x3880;
    else if (player < compare) alt = 0x3b00;
    else alt = 0x3480;
    do {
        s.attr = ((x & 0x1ff) << 16) | ((s.attr & 0xfe00ff00) | 0xb0);
        s.tile = (s.tile & ~0x3ff) | ((alt + ((player % 10) << 6)) / 32);
        func_0207ef74(data_ov002_022d0e9c, &s, 1);
        player /= 10;
        x -= 8;
    } while (player != 0);
}

