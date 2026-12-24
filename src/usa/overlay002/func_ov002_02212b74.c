typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 flag : 1;
} Obj;

extern int func_ov002_021c2e44(int a, int b);
extern void func_ov002_021e1304();

int func_ov002_02212b74(Obj *self, int unused1) {
    int r = 1;
    switch (self->id) {
    case 0x11d8:
        r = 5;
        break;
    case 0x1744:
        r = 2;
        break;
    case 0x19d0:
        r = func_ov002_021c2e44(self->flag, self->id);
        break;
    }
    func_ov002_021e1304(1 - self->flag, r, 1);
    return 0;
}
