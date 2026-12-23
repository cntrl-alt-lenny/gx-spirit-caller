typedef unsigned short u16;
typedef struct {
    u16 f0;
    u16 side : 1;
    u16 rest : 15;
} Obj;

extern int func_ov002_021bbeac(int player);
extern int func_ov002_021bae7c(int player, int id, int except);
extern int func_ov002_02280df4(Obj *self, int player, int exclude, int fallback);
extern int func_ov002_021c8470(int a, int b);

int func_ov002_022942d0(Obj *self) {
    int slot;
    if (!func_ov002_021bbeac(1 - self->side)) {
        return 0;
    }
    if (func_ov002_021bae7c(self->side, 0x13c3, -1)) {
        return 1;
    }
    slot = func_ov002_02280df4(self, self->side, -1, 0);
    if (slot >= 0) {
        if (func_ov002_021c8470(self->side, slot) >= 0x708) {
            return 1;
        }
    }
    return 0;
}
