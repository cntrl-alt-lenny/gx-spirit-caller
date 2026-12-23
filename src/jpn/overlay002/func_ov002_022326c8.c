typedef unsigned short u16;
typedef struct Card {
    u16 id;
    u16 side : 1;
    u16 unused2 : 13;
    u16 flipped : 1;
    u16 unused3 : 1;
    u16 unused4 : 5;
    u16 active : 1;
    u16 unused5 : 10;
    u16 pad[9];
    u16 effect;
    u16 owner : 1;
    u16 unused6 : 15;
} Card;
extern int func_ov002_021c83ac(int a, int b);
extern int func_ov002_021de318(int a, int b);
extern int func_ov002_021df728(Card *card, int side, int amount);
extern void func_ov002_021e2a4c(int unused0);
extern void func_ov002_021e2b6c(int unused0);
extern int func_ov002_0225761c(void *self);
int func_ov002_022326c8(Card *self) {
    int i, j;
    int total = 0;
    int mask;
    func_ov002_021e2a4c((int)self);
    mask = func_ov002_021de318((int)self, func_ov002_0225761c(self));
    for (i = 0; i < 2; i++) {
        for (j = 0; j <= 4; j++) {
            if (mask & (1 << (j + i * 16)))
                total += func_ov002_021c83ac(i, j);
        }
    }
    func_ov002_021e2b6c(func_ov002_021df728(self, 1 - self->side, total));
    return 0;
}

