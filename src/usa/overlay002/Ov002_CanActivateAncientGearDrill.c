typedef unsigned short u16;
extern int data_ov002_022cf09c[];

struct Self0220c160 {
    u16 f_0;
    u16 b0 : 1;
    u16 : 5;
    u16 kind : 6;
    u16 : 4;
};

extern int Ov002_CountFaceUpMonstersWhere(int player, void *fn);
extern int Card_IsAncientGear(int id);
extern int Ov002_CanActivateWithDiscardCost(void *effect, int arg1);

int Ov002_CanActivateAncientGearDrill(struct Self0220c160 *self, int arg1) {
    if (self->kind != 0x23) {
        if (Ov002_CountFaceUpMonstersWhere(self->b0, (void *)Card_IsAncientGear) == 0)
            return 0;
    }
    if (*(int *)((char *)data_ov002_022cf09c + (self->b0 & 1) * 0x868) == 0)
        return 0;
    return Ov002_CanActivateWithDiscardCost(self, arg1);
}
