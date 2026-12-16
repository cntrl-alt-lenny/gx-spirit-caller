typedef struct { int f0, f4; short next, f0a; } Node;
extern Node *func_02005dac(int which, int slot_i);
extern int func_0202d9f8(void);
extern void func_020944a4(int, int, int);
extern Node *func_0201e964(int, void *, void *, int, int, int, int, int, int, int, int, int);
extern char data_02104bac[], data_021040ac[];
extern unsigned int data_ov009_021adc54[];
typedef struct { unsigned char v[16]; } Table;
extern Table data_ov009_021ad82c;
typedef struct { unsigned int attr; unsigned short tile; } Sprite;
int func_ov009_021ab374(int *o) {
    int pressed = 0;
    int keys = *(unsigned short *)(data_02104bac + 0x52);
    unsigned int digits = data_ov009_021adc54[6];
    int selected = data_ov009_021adc54[7];
    Sprite sprite;
    int pos[2];
    Table table = data_ov009_021ad82c;
    int i, shift, x;
    switch (o[0]) {
    case 0: break;
    case 1: selected = 7 - ((++o[1] >> 4) % 8); break;
    case 2: if (o[4] == 0) ++o[1]; break;
    case 3: if (o[1] <= 0x180) ++o[1]; break;
    }
    if (o[4] != 0) {
        func_0202d9f8();
    } else if (o[0] < 2) {
        sprite.attr = 0xc000804d | (((199 - selected * 24) & 0x1ff) << 16);
        sprite.tile = 0x4000 | (table.v[(*(int *)(data_021040ac + 0x38) >> 2) & 15] << 3);
        func_020944a4((int)&sprite, (int)func_02005dac(1, 0), 6);
    }
    for (i = 0, shift = 0, x = 0; i < 8; shift += 4, x += 24, ++i) {
        int digit = (digits >> shift) & 15;
        int blink = 0;
        switch (o[0]) {
        case 1:
            if (i == selected) {
                if ((o[1] >> 2) & 1) blink = 1;
            }
            break;
        case 2:
        case 3:
            if ((o[1] >> 2) & 1) blink = 1;
            break;
        }
        pos[1] = 0x51000;
        pos[0] = (201 - x) << 12;
        if (digit == 15) {
            func_0201e964(1, *(char **)(o[15] + 0x2c) + 0xb0, pos, 0, 0, 0, 0, 3, 0xc00, 0, 0, 0);
        } else if (o[0] == 3) {
            func_0201e964(1, *(char **)(o[15] + 0x2c) + (20 + (blink & 1)) * 8, pos, 0, 0, 0, 0, 3, 0xc00, 0, 0, 0);
        } else {
            func_0201e964(1, *(char **)(o[15] + 0x2c) + ((blink & 1) + digit * 2) * 8, pos, 0, 0, 0, 0, 3, 0xc00, 0, 0, 0);
        }
    }
    pos[0] = 0xf000;
    pos[1] = 0x61000;
    if (keys & 0x200) pressed = 1;
    func_0201e964(1, *(char **)(o[15] + 0x2c) + ((pressed & 1) + 23) * 8, pos, 0, 0, 0, 0, 3, 0xc00, 0, 0, 0);
    pos[0] = 0xe3000;
    pos[1] = 0x61000;
    pressed = 0;
    if (keys & 0x100) pressed = 1;
    func_0201e964(1, *(char **)(o[15] + 0x2c) + ((pressed & 1) + 25) * 8, pos, 0, 0, 0, 0, 3, 0xc00, 0, 0, 0);
    return 1;
}
