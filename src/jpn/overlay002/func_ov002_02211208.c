typedef unsigned short u16;
struct Self { u16 id; u16 side:1, pad:13, flag:1, tail:1; };
extern char data_ov002_022ce1a8[];
extern char data_ov002_022cf09c[];
extern int func_ov002_0223f5dc(struct Self *self);
extern int func_ov002_022535a4(int ctx, int card_id, int arg2);
extern void func_ov002_021ae320(int a, int b);
extern void func_ov002_021af8f0(int player, int phase, int card, int arg);
extern int *func_ov002_021afa94(void);
/* Original supplies only two arguments to this four-argument thunk. */
extern int func_ov002_021d8198();
extern void func_ov002_0226af64(int arg0);
extern int func_ov002_021e277c(int arg0);
int func_ov002_02211208(struct Self *self, int unused1) {
    int player = self->side ^ self->flag;
    switch (*(int *)(data_ov002_022ce1a8 + 0x5a8)) {
    case 0x80:
        if (*(int *)(data_ov002_022cf09c + (self->side & 1) * 0x868) == 0) return 0;
        if (func_ov002_022535a4(player, self->id, func_ov002_0223f5dc(self)) == 0) {
            func_ov002_021ae320(player, 0x15);
            return 0x78;
        } else {
            func_ov002_021ae320(player, 0x33);
            return 0x7e;
        }
    case 0x7e:
        func_ov002_021af8f0(player, 6, self->id, func_ov002_0223f5dc(self));
        return 0x7d;
    case 0x7d:
        func_ov002_021d8198(player, func_ov002_021afa94());
        return 0x64;
    case 0x78:
        func_ov002_0226af64(1-player);
        return 0x64;
    case 0x64:
        func_ov002_021e277c(player);
        return 0;
    }
    return 0;
}
