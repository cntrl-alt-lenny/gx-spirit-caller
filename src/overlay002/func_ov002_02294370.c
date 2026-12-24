typedef unsigned short u16;
typedef struct {
    u16 f0;
    u16 side : 1;
    u16 rest : 15;
} Obj;

extern int func_ov002_02280df4(Obj *o, int a, int b, int c);
extern int Ov002_GetSlotAttack(int a, int b);

int func_ov002_02294370(Obj *self, int unused1) {
    int slot = func_ov002_02280df4(self, self->side, -1, 0);
    if (slot >= 0) {
        if (Ov002_GetSlotAttack(self->side, slot) >= 0x514) {
            return 1;
        }
    }
    return 0;
}
