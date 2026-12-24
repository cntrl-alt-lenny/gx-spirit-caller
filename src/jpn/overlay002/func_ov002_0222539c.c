typedef unsigned short u16;
struct Self { u16 id; u16 player:1; u16 :15; };
struct Card { unsigned int id:13; unsigned int flag:1; unsigned int :8; unsigned int kind:8; unsigned int :2; };
extern char data_ov002_022ce1a8[];
extern char data_ov002_022d008c[];
extern int data_ov002_022cd664[];
extern void func_ov002_021ae320(int a, int b);
extern int func_ov002_021ae3a4(int x);
extern void func_ov002_021af8f0(int player, int phase, int card, int arg);
extern int *func_ov002_021afa94(void);
extern int func_ov002_021bb83c(int arg0);
extern void func_ov002_021d46ac(u16 a, u16 b, u16 c, u16 d);
/* The original supplies only two arguments to the four-argument thunk. */
extern int func_ov002_021d8198();
extern void func_ov002_021e2728(int player);
extern int func_ov002_021e277c(int arg0);
extern void func_ov002_021e2a2c(int arg0);
extern int func_ov002_022535a4(int ctx, int card_id, int arg2);
extern void func_ov002_0226af64(int arg0);
extern void func_ov002_0226afe0(int arg0, int arg1, int arg2);
int func_ov002_0222539c(struct Self *self) {
    switch (*(int *)(data_ov002_022ce1a8 + 0x5a8)) {
    case 128:
        if (func_ov002_022535a4(self->player, self->id, 0) == 0) {
            func_ov002_021ae320(self->player, 13);
            return 120;
        } else {
            func_ov002_021ae320(self->player, 94);
            return 127;
        }
    case 127:
        func_ov002_021af8f0(self->player, 6, self->id, 0);
        return 126;
    case 126:
        func_ov002_0226afe0(1 - self->player, self->id, ((struct Card *)func_ov002_021afa94())->id);
        return 125;
    case 125:
        if (func_ov002_021bb83c(0x159d)) {
            if (data_ov002_022cd664[self->player] == 1)
                *(int *)(data_ov002_022d008c + 0xd44) = 1;
            else
                func_ov002_021ae3a4(0x131);
        } else {
            *(int *)(data_ov002_022d008c + 0xd44) = 0;
        }
        return 124;
    case 124:
        if (*(int *)(data_ov002_022d008c + 0xd44)) {
            func_ov002_021d8198(self->player, func_ov002_021afa94());
        } else {
            int flag;
            struct Card *card;
            func_ov002_021e277c(self->player);
            flag = self->player ? 0x8000 : 0;
            card = (struct Card *)func_ov002_021afa94();
            func_ov002_021d46ac((u16)(flag | 0x57), 13, (u16)(((struct Card *)func_ov002_021afa94())->kind * 2 + card->flag), 0);
            func_ov002_021e2728(self->player);
            func_ov002_021e2a2c(30);
            func_ov002_021e2728(self->player);
            return 0;
        }
        return 100;
    case 120:
        func_ov002_0226af64(1 - self->player);
        return 100;
    case 100:
        func_ov002_021e277c(self->player);
        return 1;
    default:
        return 0;
    }
}
