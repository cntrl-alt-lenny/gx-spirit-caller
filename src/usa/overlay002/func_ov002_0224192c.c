typedef unsigned short u16;
struct Self { u16 id; u16 player:1; u16 slot:5; u16 rest:10; u16 pad[2]; u16 value; };
struct S0223dad0;
extern int data_ov002_022ce1a8[];
extern int data_ov002_022d008c[];
extern void func_ov002_021ae320(int a, int b);
extern void Ov002_OpenCardList(int player, int event, int id, int arg3);
extern void Ov002_QueueSetSlotCounter(int flag, int arg1, int arg2);
extern void func_ov002_0223d9e0(struct S0223dad0 *self, unsigned short val);
extern void func_ov002_0226afe0(int arg0, int arg1, int arg2);
int func_ov002_0224192c(struct Self *self) {
    switch (data_ov002_022ce1a8[0x16e]) {
    case 0:
        func_ov002_021ae320(self->player, 0x91);
        data_ov002_022ce1a8[0x16e]++;
        return 0;
    case 1:
        switch (self->id) {
        case 0x1368:
            Ov002_OpenCardList(self->player, 0x4b, self->id, 0);
            break;
        case 0x1568:
            Ov002_OpenCardList(self->player, 0x4d, self->id, 0);
            break;
        case 0x15de:
        case 0x169d:
        case 0x16d3:
        case 0x1803:
            Ov002_OpenCardList(self->player, 0x4c, self->id, 0);
            break;
        }
        data_ov002_022ce1a8[0x16e]++;
        return 0;
    case 2:
        func_ov002_0223d9e0((struct S0223dad0 *)self, (u16)data_ov002_022d008c[0x351]);
        Ov002_QueueSetSlotCounter(self->player, self->slot, self->value);
        data_ov002_022ce1a8[0x16e]++;
        return 0;
    case 3:
        func_ov002_0226afe0(1 - self->player, self->id, self->value);
        return 1;
    default:
        return 1;
    }
}
