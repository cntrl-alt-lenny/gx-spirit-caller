typedef struct { unsigned int attr; unsigned short tile, pad; } Sprite;
extern int func_0207f05c(void *, const void *, int);
extern int data_ov002_022cd3f4[];
extern int data_ov002_022cd73c[];
typedef struct { int value; int rest[13]; } PlayerField;
extern PlayerField data_ov002_022cd428[];
extern PlayerField data_ov002_022cd434[], data_ov002_022cd438[];
extern PlayerField data_ov002_022cd43c[], data_ov002_022cd440[];
extern unsigned char data_ov002_022d0f7c[];
void func_ov002_022b4380(int *p, int side) {
    Sprite s;
    int alt, player, x, i, value, compare;
    if (p[24] == 0) return;
    if (data_ov002_022cd3f4[2] != 0 && side != data_ov002_022cd3f4[0]) return;
    s.attr = 0x2000;
    s.tile = 0;
    x = side == data_ov002_022cd73c[1] ? 0x20 : 0x98;
    player = side == data_ov002_022cd3f4[0] ? data_ov002_022cd3f4[0] : 1 - data_ov002_022cd3f4[0];
    alt = 0;
    if (side != data_ov002_022cd3f4[0]) {
        if (data_ov002_022cd428[player].value != 0) alt = 1;
    }
    i = 0;
    do {
        s.attr = ((x & 0x1ff) << 16) | ((s.attr & 0xfe00ff00) | 0xb0);
        s.tile = (s.tile & ~0x3ff) | ((0x3480 + ((alt * 3 + 10 + i) << 6)) / 32);
        func_0207f05c(data_ov002_022d0f7c, &s, 1);
        x += 8;
        i++;
    } while (i < 3);
    x += 0x28;
    if (alt != 0) {
        value = data_ov002_022cd440[player].value;
        compare = data_ov002_022cd438[player].value;
    } else {
        value = data_ov002_022cd43c[player].value;
        compare = data_ov002_022cd434[player].value;
    }
    player = value;
    if (player > compare) alt = 0x3880;
    else if (player < compare) alt = 0x3b00;
    else alt = 0x3480;
    do {
        s.attr = ((x & 0x1ff) << 16) | ((s.attr & 0xfe00ff00) | 0xb0);
        s.tile = (s.tile & ~0x3ff) | ((alt + ((player % 10) << 6)) / 32);
        func_0207f05c(data_ov002_022d0f7c, &s, 1);
        player /= 10;
        x -= 8;
    } while (player != 0);
}

