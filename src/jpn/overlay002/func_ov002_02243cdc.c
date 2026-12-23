typedef unsigned short u16;
struct S0223dad0 {
    u16 id;
    u16 side:1;
    u16 rest:15;
    u16 pad;
    u16 lo:8;
    u16 hi:8;
    u16 arr[1];
};
struct Ov002Self;
struct State { char pad[0x5b8]; int state; };
struct Values { char pad[0xd70]; int a; int b; int c; };
extern struct State data_ov002_022ce1a8;
extern struct Values data_ov002_022d008c;
extern int func_ov002_02243c40(struct Ov002Self *self, int player, int idx);
extern int func_ov002_02257790(void *self, int (*fn)());
extern void func_ov002_021ae320(int a, int b);
extern int func_ov002_022592c0(int a, int b, int c);
extern void func_ov002_02259274(int arg0, int arg1, int arg2);
extern int func_ov002_0225930c(void);
extern int func_ov002_021d8680(int arg0, int arg1);
extern void func_ov002_0223d9e0(struct S0223dad0 *self, unsigned short val);
int func_ov002_02243cdc(struct S0223dad0 *self) {
    int a, b;
    switch (data_ov002_022ce1a8.state) {
    case 0:
        if (func_ov002_02257790(self, func_ov002_02243c40) == 0)
            return -1;
        func_ov002_021ae320(self->side, 0x9b);
        func_ov002_022592c0(self->side, self->id, (int)func_ov002_02243c40);
        data_ov002_022ce1a8.state++;
        return 0;
    case 2:
    case 4:
        func_ov002_02259274(self->side, self->id, (int)func_ov002_02243c40);
        data_ov002_022ce1a8.state++;
        return 0;
    case 1:
    case 3:
    case 5:
        if (func_ov002_0225930c() != 0) {
            a = data_ov002_022d008c.a;
            b = data_ov002_022d008c.b + data_ov002_022d008c.c;
            func_ov002_021d8680(a, b);
            func_ov002_0223d9e0(self, (u16)((unsigned char)a | ((unsigned char)b << 8)));
            if (func_ov002_02257790(self, func_ov002_02243c40) == 0)
                return 1;
            data_ov002_022ce1a8.state++;
            return 0;
        }
        if (self->hi != 0)
            return 1;
        data_ov002_022ce1a8.state--;
        return 0;
    }
    return 1;
}
