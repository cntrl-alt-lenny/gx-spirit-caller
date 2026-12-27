struct node;
extern unsigned short Ov002_GetTargetSlot(struct node *self, int idx);
extern int Ov002_GetEquippedSlot(int player, int slot);
extern int func_ov002_021c1ef0(void *card, int side, int slot);
extern int Ov002_CanRetargetEquip(int player, int slot, int targetPlayer, int targetSlot);

int Ov002_FitsNewEquipTarget(void *self, int a1, int a2) {
    int lo, hi;
    int r;
    unsigned short v16;
    unsigned short packed;
    int m1, m2;

    lo = Ov002_GetTargetSlot((struct node *)self, 0) & 0xff;
    /* Keep the halfword conversion before extracting the high byte. */
    r = Ov002_GetTargetSlot((struct node *)self, 0);
    v16 = (unsigned short)r;
    hi = (v16 >> 8) & 0xff;

    r = Ov002_GetEquippedSlot(lo, hi);

    if (!func_ov002_021c1ef0(self, a1, a2)) {
        return 0;
    }

    if (r == 0xffff) {
        goto ret0;
    }

    m1 = (unsigned char)a1;
    m2 = (unsigned char)a2;
    packed = (unsigned short)(m1 | (m2 << 8));
    if (r == packed) {
        goto ret0;
    }

    if (Ov002_CanRetargetEquip(lo, hi, a1, a2) != 0) {
        return 1;
    }
ret0:
    return 0;
}
