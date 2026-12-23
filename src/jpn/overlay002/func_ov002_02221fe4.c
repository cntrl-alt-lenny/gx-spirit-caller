struct Self { unsigned short id; unsigned short bit : 1; unsigned short rest : 15; unsigned short pad[3]; unsigned short flag; };
struct State { char pad[0x5a8]; int state; };
struct Command { char pad[0xd70]; int a; int b; int c; };
extern struct State data_ov002_022ce1a8;
extern struct Command data_ov002_022d008c;
extern int func_ov002_022576f4(void *self);
extern void func_ov002_021ae320(int a, int b);
extern void func_ov002_02259274(int arg0, int arg1, int arg2);
extern int func_ov002_02257564(int arg0, int arg1, int arg2);
extern int func_ov002_0225930c(void);
extern int func_ov002_021de820(int a, int b, int c);
extern int func_ov002_0220e66c(void *self, int unused1);
int func_ov002_02221fe4(struct Self *self, int arg) {
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (!func_ov002_022576f4(self)) return 0;
        func_ov002_021ae320(self->bit, 0x6e);
        func_ov002_02259274(self->bit, self->id, (int)func_ov002_02257564);
        return 0x7f;
    case 0x7f:
        if (func_ov002_0225930c()) {
            if (func_ov002_021de820((int)self, data_ov002_022d008c.a, data_ov002_022d008c.b + data_ov002_022d008c.c)) return 0x7e;
            return 0;
        }
        return 0x80;
    case 0x7e:
        self->flag = 1;
        func_ov002_0220e66c(self, arg);
        return 0;
    }
    return 0;
}
