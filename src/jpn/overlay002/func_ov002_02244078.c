struct Card {
    unsigned short id;
    unsigned short bit : 1;
    unsigned short rest : 15;
};
struct State { char pad[0x5b8]; int state; };
struct Request { char pad[0xd70]; int player; int slot; int extra; };
extern struct State data_ov002_022ce1a8;
extern struct Request data_ov002_022d008c;
extern void func_ov002_021ae320(int a, int b);
extern void func_ov002_02259274(int arg0, int arg1, int arg2);
extern int func_ov002_0225930c(void);
extern void func_ov002_0223dbd0(struct Card *self, int player, int slot);
extern int func_ov002_021f26c4(struct Card *self, int player, int slot);
extern int func_ov002_021f1f9c(struct Card *self, int player, int slot);

int func_ov002_02244078(struct Card *self) {
    switch (data_ov002_022ce1a8.state) {
    case 0:
        func_ov002_021ae320(self->bit, 0x7c);
        func_ov002_02259274(self->bit, self->id, (int)func_ov002_021f26c4);
        data_ov002_022ce1a8.state++;
        return 0;
    case 2:
        func_ov002_021ae320(self->bit, 0x64);
        func_ov002_02259274(self->bit, self->id, (int)func_ov002_021f1f9c);
        data_ov002_022ce1a8.state++;
        return 0;
    case 1:
    case 3:
        if (func_ov002_0225930c()) {
            func_ov002_0223dbd0(self, data_ov002_022d008c.player,
                data_ov002_022d008c.slot + data_ov002_022d008c.extra);
            data_ov002_022ce1a8.state++;
            return 0;
        } else {
            data_ov002_022ce1a8.state--;
            return 0;
        }
    default:
        return 1;
    }
}
