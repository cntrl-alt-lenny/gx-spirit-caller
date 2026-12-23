struct Self { unsigned short id; unsigned short side:1; unsigned short rest:15; };
struct Card { unsigned int id:13; unsigned int rest:19; };
extern char data_ov002_022ce1a8[];
extern char data_ov002_022cf098[];
extern char data_ov002_022cf08c[];
extern char data_ov002_022d0d8c[];
extern int func_0202e1e0(int x);
extern int func_ov002_021bc538(int arg0);
extern int func_ov002_021ca1d8(int a);
extern int func_ov002_021ca360(int arg0, int arg1);
extern void func_ov002_021d7880(void *arg0, int arg1, int arg2);
extern void func_ov002_0226aea4(int arg0, int arg1, int arg2);
extern int func_ov002_0227acc8(int side, void *p, int c, int d);
int func_ov002_0222bcb8(struct Self *self) {
    int slot;
    int card;
    switch (*(int *)(data_ov002_022ce1a8 + 0x5a8)) {
    case 0x80:
        if (!func_ov002_021bc538(self->side)) return 0;
        if (!func_ov002_021ca1d8(self->side)) return 0;
        if (!*(int *)(data_ov002_022cf098 + (self->side & 1) * 0x868)) return 0;
        func_ov002_0226aea4(1 - self->side, self->id, 0);
        return 0x7f;
    case 0x7f:
        slot = *(unsigned short *)(data_ov002_022d0d8c + 0xb0);
        card = ((struct Card *)(data_ov002_022cf08c + (self->side & 1) * 0x868 + slot * 4 + 0x120))->id;
        if (func_0202e1e0(card) && func_ov002_021ca360(self->side, card)) {
            func_ov002_0227acc8(self->side, data_ov002_022cf08c + (self->side & 1) * 0x868 + 0x120 + slot * 4, 1, 0);
        } else {
            func_ov002_021d7880((void *)self->side, slot, 0);
        }
        return 0;
    }
    return 0;
}

