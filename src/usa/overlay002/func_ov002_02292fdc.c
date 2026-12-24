typedef struct {
    unsigned short f0;
    unsigned short flag0 : 1;
    unsigned short field : 5;
    unsigned short : 10;
} Card021c1e44;
extern int func_ov002_0228c350(int side);
extern int Ov002_EffectFitsSlot(int a0, int a1, int a2);
extern int func_ov002_021c1d64(Card021c1e44 *a0, int a1, int a2);
extern int Ov002_CanChangeControl(int side, int slot, int id);
extern int Ov002_GetSlotCardId(int side, int slot);
extern int Ov002_GetSlotAttack(int a, int b);
int func_ov002_02292fdc(Card021c1e44 *self, int unused1) {
    int i;
    int excluded2, excluded1, minimum;
    if (func_ov002_0228c350(self->flag0) != 0) return 1;
    excluded2 = 0x1596;
    excluded1 = 0x13c3;
    minimum = 0x708;
    for (i = 0; i < 5; i++) {
        if (Ov002_EffectFitsSlot((int)self, 1 - self->flag0, i) != 0 &&
            func_ov002_021c1d64(self, 1 - self->flag0, i) == 0 &&
            Ov002_CanChangeControl(1 - self->flag0, i, self->f0) != 0) {
            int id = Ov002_GetSlotCardId(1 - self->flag0, i);
            switch (id) { case 0x13c3: case 0x1596: continue; }
            if (Ov002_GetSlotAttack(1 - self->flag0, i) >= minimum) return 1;
        }
    }
    return 0;
}




