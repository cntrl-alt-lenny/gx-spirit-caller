typedef unsigned short u16;
struct Self { u16 id; u16 player:1; u16 rest:15; };
struct node;
struct Target;
struct State { char pad[0x5b8]; int state; };
struct Card { unsigned id:13; unsigned rest:19; char pad[16]; };
struct Table { char pad[0x30]; struct Card cards[100]; char rest[104]; };
extern struct State data_ov002_022ce1a8;
extern int data_ov002_022cd664[];
extern struct Table data_ov002_022cf08c[];
extern int data_ov002_022d008c[];
extern int func_0202b0ac(int a0);
extern void func_ov002_021ae320(int a, int b);
extern void func_ov002_0223dbd0(struct Target *self, int side, int slot);
extern u16 func_ov002_0223dda4(struct node *arg0, int arg1);
extern int func_ov002_02241008(void *self, int a1, int a2);
extern int func_ov002_022574e0(int a0, int a1, int a2);
extern int func_ov002_022576f4(void *self);
extern int func_ov002_02257790(void *self, int (*fn)());
extern void func_ov002_02259274(int arg0, int arg1, int arg2);
extern int func_ov002_0225930c(void);
extern void func_ov002_0229cd4c(char *out, int fmt, int arg);
int func_ov002_022410bc(struct Self *self) {
    char buf[0x100];
    int side, slot, i;
    int packed; int low, high; u16 v16;
    switch (data_ov002_022ce1a8.state) {
    case 0:
        if (!func_ov002_022576f4(self)) return 1;
        func_ov002_021ae320(self->player, 0x8b);
        func_ov002_02259274(self->player, self->id, (int)func_ov002_022574e0);
        data_ov002_022ce1a8.state++;
        return 0;
    case 2:
        if (!func_ov002_02257790(self, func_ov002_02241008)) return 1;
        if (data_ov002_022cd664[self->player] == 1) {
            side = (unsigned char)func_ov002_0223dda4((struct node *)self, 0) ^ 1;
            for (i = 0; i < 2; i++, side ^= 1) {
                for (slot = 0; slot <= 4; slot++) {
                    if (func_ov002_02241008(self, side, slot)) {
                        func_ov002_0223dbd0((struct Target *)self, side, slot);
                        return 1;
                    }
                }
            }
            return 1;
        } else {
            packed = func_ov002_0223dda4((struct node *)self, 0);
            low = (unsigned char)packed;
            v16 = (u16)packed;
            high = (v16 >> 8) & 0xff;
            func_ov002_0229cd4c(buf, 0x8c, func_0202b0ac(data_ov002_022cf08c[low & 1].cards[high].id));
            func_ov002_021ae320(self->player, (int)buf);
            func_ov002_02259274(self->player, self->id, (int)func_ov002_02241008);
            data_ov002_022ce1a8.state++;
            return 0;
        }
    case 1:
    case 3:
        if (func_ov002_0225930c()) {
            func_ov002_0223dbd0((struct Target *)self, data_ov002_022d008c[0x35c], data_ov002_022d008c[0x35d] + data_ov002_022d008c[0x35e]);
            data_ov002_022ce1a8.state++;
            return 0;
        } else {
            data_ov002_022ce1a8.state--;
            return 0;
        }
        return 0;
    default: return 1;
    }
}





