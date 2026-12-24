/* func_ov002_021f495c: helper(bit0, fld5, 0xfb6, 2, 0); return 1.
 * 5-arg helper with stack-spilled 5th arg = 0.
 */

struct F021f4a4c_F2 {
    unsigned short bit0 : 1;
    unsigned short fld5 : 5;
    unsigned short rest : 10;
};
struct F021f4a4c_Self {
    unsigned short pad0;
    struct F021f4a4c_F2 f2;
};

extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);

int func_ov002_021f495c(struct F021f4a4c_Self *self, int unused1) {
    Ov002_QueueAddSlotEffect(self->f2.bit0, self->f2.fld5, 0xfb6, 2, 0);
    return 1;
}
