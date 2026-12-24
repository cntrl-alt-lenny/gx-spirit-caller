/* `int r = helper1(self); if (r == 1) helper2(...); return r;`. The `mov #0; ldrh r0, ...` dead-store
 * is mwcc's argument-load shuffle for the `0` literal that the bitfield extract clobbers — eager move
 * from constant pool with the immediate value the bitfield-load eclipses.
 */

struct F021f8760_F2 {
    unsigned short bit0  : 1;
    unsigned short multi : 5;        /* bits 1..5 of halfword */
    unsigned short rest  : 10;
};
struct F021f8760_Self {
    unsigned short f0;
    struct F021f8760_F2 f2;
};

extern int func_ov002_021f4994(struct F021f8760_Self *self, void *);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);

int func_ov002_021f8670(struct F021f8760_Self *self, void *arg1) {
    int r = func_ov002_021f4994(self, arg1);
    if (r == 1) {
        Ov002_QueueAddSlotEffect(self->f2.bit0, self->f2.multi, 0x16cb, 2, 0);
    }
    return r;
}
