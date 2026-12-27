struct Self {
    char _pad0[2];
    struct {
        unsigned short bit0   : 1;
        unsigned short subrow : 5;
        unsigned short _rest  : 10;
    } f2;
};

extern int data_ov002_022cf17c[];
extern int func_ov002_021c23ac(int player, int index);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_CountFreeMonsterZonesFor(void *self, int bit0);
extern int Ov002_IsZoneUsable(int side, int slot);

/* Ov002_CanActivateSendSelfForTwoZones: gate func_ov002_021c23ac(bit0,subrow) and
 * Ov002_CanSpecialSummon(bit0); require
 * Ov002_CountFreeMonsterZonesFor(self,bit0)+Ov002_IsZoneUsable(bit0,subrow) >= 2;
 * final result is data_ov002_022cf17c[bit0*0x868] >= 2. */
int Ov002_CanActivateSendSelfForTwoZones(struct Self *self) {
    if (func_ov002_021c23ac(self->f2.bit0, self->f2.subrow) == 0)
        return 0;

    if (Ov002_CanSpecialSummon(self->f2.bit0) == 0)
        return 0;

    int a = Ov002_CountFreeMonsterZonesFor(self, self->f2.bit0);
    int b = Ov002_IsZoneUsable(self->f2.bit0, self->f2.subrow);
    if (a + b < 2)
        return 0;

    unsigned int count =
        *(unsigned int *)((char *)data_ov002_022cf17c + (self->f2.bit0 & 1) * 0x868);
    return count >= 2;
}
