typedef unsigned short u16;
struct Obj { u16 id; u16 side:1; u16 rest:15; };
struct State { char pad[0x5b4]; int step; };
struct Pending { char pad[0xd70]; int side; int unused; int index; };
struct Card { unsigned int low:13; unsigned int bit:1; unsigned int mid:8; unsigned int value:8; unsigned int high:2; };
struct Player { char pad[0x120]; struct Card cards[0x1d2]; };
extern struct State data_ov002_022ce1a8;
extern int data_ov002_022cd664[];
extern struct Pending data_ov002_022d008c;
extern struct Player data_ov002_022cf08c[];
extern int func_ov002_021f4994(struct Obj *, int);
extern void func_ov002_021ae320(int a, int b);
extern int func_ov002_022106c4(int a, int b, int c);
extern void func_ov002_022903f0(int, int, int (*)(int,int,int));
extern void func_ov002_02259204(int arg0);
extern int func_ov002_0225930c(void);
extern int func_ov002_021e269c(int arg0, int arg1);
extern void func_ov002_021d70f0(int,int,int);
int func_ov002_021f853c(struct Obj *self, int arg) {
    switch (data_ov002_022ce1a8.step) {
    default: {
        int result = func_ov002_021f4994(self, arg);
        if (result != 1) return result;
        data_ov002_022ce1a8.step = 10;
        return 0;
    }
    case 10:
        func_ov002_021ae320(self->side, 0x4c);
        if (data_ov002_022cd664[self->side] == 1)
            func_ov002_022903f0(self->side, 2, func_ov002_022106c4);
        else
            func_ov002_02259204((int)func_ov002_022106c4);
        data_ov002_022ce1a8.step++;
        return 0;
    case 11:
        if (func_ov002_0225930c() != 0) {
            int side = data_ov002_022d008c.side;
            int index = data_ov002_022d008c.index;
            struct Player *player = &data_ov002_022cf08c[side & 1];
            struct Card *card = &player->cards[index];
            func_ov002_021e269c(side, card->value * 2 + card->bit);
            func_ov002_021d70f0(side, index, 0);
            return 1;
        }
        data_ov002_022ce1a8.step--;
        return 0;
    }
}

