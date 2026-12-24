typedef unsigned short u16;
typedef struct {
    u16 f0;
    u16 side : 1;
    u16 rest : 15;
} Obj;

extern int Ov002_CountFieldCardsIncludingBattle(int player);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int func_ov002_02280df4(Obj *self, int player, int exclude, int fallback);
extern int Ov002_GetSlotAttack(int a, int b);

int Ov002_AiUsesBlastWithChain(Obj *self) {
    int slot;
    if (!Ov002_CountFieldCardsIncludingBattle(1 - self->side)) {
        return 0;
    }
    if (Ov002_CountActiveCardsOf(self->side, 0x13c3, -1)) {
        return 1;
    }
    slot = func_ov002_02280df4(self, self->side, -1, 0);
    if (slot >= 0) {
        if (Ov002_GetSlotAttack(self->side, slot) >= 0x708) {
            return 1;
        }
    }
    return 0;
}
