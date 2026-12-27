/* Ov002_CanActivateWhileUnequipped: helper(bit0, fld5) == 0xffff. */

struct F0220d398_F2 {
    unsigned short bit0 : 1;
    unsigned short fld5 : 5;
    unsigned short rest : 10;
};
struct F0220d398_Self {
    unsigned short pad0;
    struct F0220d398_F2 f2;
};

extern int Ov002_GetEquippedSlot(unsigned int player, unsigned int slot);

int Ov002_CanActivateWhileUnequipped(struct F0220d398_Self *self) {
    return Ov002_GetEquippedSlot(self->f2.bit0, self->f2.fld5) == 0xffff;
}
