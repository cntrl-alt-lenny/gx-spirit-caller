typedef unsigned short u16;
struct Self {
    u16 f0;
    u16 bit0:1;
    u16 pad1:11;
    u16 kind:2;
    u16 bit14:1;
    u16 pad2:1;
};
struct SelfDE04 {
    char _pad[6];
    union U6 { u16 raw; struct { u16 byte0:8; u16 byte1:8; } b; } f6;
};
struct State { char pad[0x5b8]; int step; };
struct Word { unsigned pad:13; unsigned bit13:1; unsigned pad2:8; unsigned byte22:8; unsigned pad3:2; };
extern struct State data_ov002_022ce1a8;
extern int func_ov002_0223f5dc(struct Self *self);
extern void func_ov002_021ae320(int a, int b);
extern void Ov002_OpenCardList(int player, int phase, int card, int arg);
extern int *Ov002_GetChosenListCard(void);
extern int func_ov002_021afac0(void);
extern void func_ov002_0223dd14(struct SelfDE04 *self, int arg1, int arg2, int arg3);
extern int Ov002_CountListableCards(int self, int arg1, int arg2);
int func_ov002_0223f938(struct Self *self, int unused1) {
    int player = self->bit0 ^ self->bit14;
    int value = func_ov002_0223f5dc(self);
    switch (data_ov002_022ce1a8.step) {
    case 0:
        if (Ov002_CountListableCards(player, self->f0, value) == 0) {
            return self->kind == 2 ? -1 : 1;
        }
        func_ov002_021ae320(player, 0x5e);
        data_ov002_022ce1a8.step++;
        return 0;
    case 1:
        Ov002_OpenCardList(player, 6, self->f0, value);
        data_ov002_022ce1a8.step++;
        return 0;
    case 2: {
        int *a = Ov002_GetChosenListCard();
        int b = func_ov002_021afac0();
        int *c = Ov002_GetChosenListCard();
        int *d = Ov002_GetChosenListCard();
        func_ov002_0223dd14((struct SelfDE04 *)self, ((struct Word *)a)->bit13, b, ((struct Word *)d)->byte22 * 2 + ((struct Word *)c)->bit13);
        break;
    }
    }
    return 1;
}

