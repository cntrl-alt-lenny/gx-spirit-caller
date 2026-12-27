struct Self {
    unsigned short f0;
    unsigned short b0 : 1;
    unsigned short idx : 5;
    unsigned short kind : 6;
    unsigned short rest : 4;
};
extern int Ov002_GetEquippedSlot(int player, int slot);
extern int Ov002_GetSlotLinkKind(int player, int slot, int sourcePlayer, int sourceSlot);
extern int Ov002_CanActivateDefenceBattleEvent(void *self, int arg1);

int Ov002_CanActivateEquipLinkOrDefenceBattle(struct Self *self, int arg1) {
    if (self->kind == 2) {
        int value = Ov002_GetEquippedSlot(self->b0, self->idx);
        unsigned char lo = value;
        unsigned char hi = (unsigned short)value >> 8;
        if (value != 0xffff) {
            if (Ov002_GetSlotLinkKind(lo, hi, self->b0, self->idx) == 10)
                return 1;
        }
        return 0;
    }
    return Ov002_CanActivateDefenceBattleEvent(self, arg1);
}
