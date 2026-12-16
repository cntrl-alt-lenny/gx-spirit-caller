struct Self {
    unsigned short f0;
    unsigned short b0 : 1;
    unsigned short idx : 5;
    unsigned short kind : 6;
    unsigned short rest : 4;
};
extern int func_ov002_021b3618(int player, int idx);
extern int func_ov002_021b34f4(int row_sel, int col_idx, int lo_want, int hi_want);
/* Both callers forward r1 unchanged, though the current definition only uses self. */
extern int func_ov002_02203930(void *self, int arg1);

int func_ov002_022021b8(struct Self *self, int arg1) {
    if (self->kind == 2) {
        int value = func_ov002_021b3618(self->b0, self->idx);
        unsigned char lo = value;
        unsigned char hi = (unsigned short)value >> 8;
        if (value != 0xffff) {
            if (func_ov002_021b34f4(lo, hi, self->b0, self->idx) == 10)
                return 1;
        }
        return 0;
    }
    return func_ov002_02203930(self, arg1);
}
