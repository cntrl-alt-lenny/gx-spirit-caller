typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 flag : 1;
} Obj;

extern int Ov002_CountInGrave(int a, int b);
extern void Ov002_SendDeckTopToGrave(int a, int b, int c);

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
        r = Ov002_CountInGrave(self->flag, self->id);
        break;
    }
    Ov002_SendDeckTopToGrave(1 - self->flag, r, 1);
    return 0;
}
