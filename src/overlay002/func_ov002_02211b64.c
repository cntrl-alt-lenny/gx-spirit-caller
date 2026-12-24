typedef struct {
    unsigned short w0;
    unsigned short bit0:1, pad1:13, bit14:1, pad15:1;
} S021ff3bc;
struct Card { unsigned int id:13, rest:19; };
extern char data_ov002_022ce288[];
extern int data_ov002_022cd73c[];
extern int Card_IsLvMonster(int unused0);
extern void func_ov002_021ae400(int a, int b);
extern void Ov002_OpenCardList(int player, int phase, int card, int arg);
extern int *Ov002_GetChosenListCard(void);
extern void func_ov002_021b0c04(int self, int arg1);
extern int Ov002_FindFreeMonsterZone(int arg0);
extern void Ov002_QueueSetHandOpen(int self_thing, int arg1);
extern void Ov002_QueueDeckShuffle(int arg0);
extern int func_ov002_021ff3bc(void *p, int unused1);
extern int func_ov002_0223f6c4(S021ff3bc *self);
extern int Ov002_ListCards(int ctx, int card_id, int arg2);
extern void func_ov002_0226b054(int arg0);
extern void func_ov002_0227adb8(int side, void *p, int c, int d);
int func_ov002_02211b64(S021ff3bc *self, int arg1) {
    int player = self->bit0 ^ self->bit14;
    int flag;
    switch (*(int *)(data_ov002_022ce288 + 0x5a8)) {
    case 0x80:
        if (func_ov002_021ff3bc(self, arg1) == 0) return 0;
        if (self->w0 == 0x17f5) {
            if (func_ov002_0223f6c4(self) == 0) return 0;
        }
        if (Ov002_ListCards(player, self->w0, func_ov002_0223f6c4(self)) == 0) {
            func_ov002_021ae400(player, 0x122);
            return 0x78;
        }
        func_ov002_021ae400(player, 0x11d);
        return 0x7f;
    case 0x7f:
        Ov002_OpenCardList(player, 6, self->w0, func_ov002_0223f6c4(self));
        return 0x7e;
    case 0x7e:
        flag = 0;
        switch (self->w0) {
        case 0x10e4:
            if ((((struct Card *)Ov002_GetChosenListCard())->id) == 0xfe5) flag = 1;
            break;
        case 0x1529: case 0x1642: case 0x165a: case 0x167d:
        case 0x17af: case 0x17c9: case 0x17d3: case 0x17da:
        case 0x1814: case 0x1817: case 0x187e: case 0x18a3:
        case 0x1907: case 0x195c: case 0x19b1: case 0x19b5: case 0x19d8:
            flag = 1;
            break;
        }
        if (player == data_ov002_022cd73c[1]) {
            if (Card_IsLvMonster(((struct Card *)Ov002_GetChosenListCard())->id) != 0)
                func_ov002_021b0c04(0x32, 1);
        }
        *(int *)(data_ov002_022ce288 + 0x5ac) = Ov002_FindFreeMonsterZone(player);
        func_ov002_0227adb8(player, Ov002_GetChosenListCard(), 1,
            (unsigned short)flag | (self->w0 << 16));
        return 0x7d;
    case 0x7d:
        Ov002_QueueDeckShuffle(player);
        return 1;
    case 0x78:
        Ov002_QueueSetHandOpen(player, 1);
        return 0x77;
    case 0x77:
        func_ov002_0226b054(1-player);
        return 0x76;
    case 0x76:
        Ov002_QueueSetHandOpen(player, 0);
        return 0x75;
    case 0x75:
        Ov002_QueueDeckShuffle(player);
        return 0;
    }
    return 0;
}


