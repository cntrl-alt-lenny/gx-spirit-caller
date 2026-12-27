/* Ov002_ResolveGreed: helper1(self); helper2(bit0, fld5, f0, 1); return 0.
 *
 *   push {r4, lr}; mov r4, r0
 *   bl helper1(self)
 *   ldrh r0 (f2); ldrh r2 (f0); mov r3, #1
 *   lsl ip, r0, #31; lsl r1, r0, #26; lsr r0; lsr r1
 *   bl helper2(bit0, fld5, f0, 1)
 *   mov r0, #0; pop
 */

struct F0222f648_F2 {
    unsigned short bit0 : 1;
    unsigned short fld5 : 5;
    unsigned short rest : 10;
};
struct F0222f648_Self {
    unsigned short f0;
    struct F0222f648_F2 f2;
};

extern int Ov002_ResolveLifePointChanges(struct F0222f648_Self *effect, int);
extern void Ov002_QueueRemoveSlotEffect(unsigned int player, unsigned int slot,
        unsigned short effect, unsigned int all);

int Ov002_ResolveGreed(struct F0222f648_Self *self, int arg1) {
    Ov002_ResolveLifePointChanges(self, arg1);
    Ov002_QueueRemoveSlotEffect(self->f2.bit0, self->f2.fld5, self->f0, 1);
    return 0;
}
