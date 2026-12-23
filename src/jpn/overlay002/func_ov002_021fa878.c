typedef struct { unsigned short id; unsigned short bit0:1; unsigned short rest:15; } Self;
extern struct { char pad[0x5b4]; int state; } data_ov002_022ce1a8;
extern struct { char pad[0xd70]; int a; int b; int c; } data_ov002_022d008c;
extern void func_ov002_021ae320(int a, int b);
extern int func_ov002_021debec(void *arg0, int arg1, int arg2);
extern int func_ov002_021f4004(unsigned short *p);
extern int func_ov002_022574e0(int a0, int a1, int a2);
extern void func_ov002_02259274(int arg0, int arg1, int arg2);
extern int func_ov002_0225930c(void);
extern void func_ov002_0226adb8(int arg0, int arg1, int arg2, int arg3);
int func_ov002_021fa878(Self *self) {
    switch (data_ov002_022ce1a8.state) {
    case 0:
        func_ov002_021ae320(self->bit0, 0x3a);
        func_ov002_02259274(self->bit0, self->id, (int)func_ov002_022574e0);
        data_ov002_022ce1a8.state++;
        return 0;
    case 1:
        if (func_ov002_0225930c()) {
            func_ov002_021debec(self, data_ov002_022d008c.a, data_ov002_022d008c.b + data_ov002_022d008c.c);
            data_ov002_022ce1a8.state++;
            return 0;
        } else {
            data_ov002_022ce1a8.state--;
            return 0;
        }
    case 2:
        func_ov002_0226adb8(self->bit0, func_ov002_021f4004(&self->id), 0, 0);
        return 1;
    default:
        return 1;
    }
}
