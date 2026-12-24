/* func_ov002_02200658: helper(bit0, !bit0) early + helper(bit0, f0, 0) > 0.
 *
 *     bl helper1(bit0, 1-bit0); cmp #0; beq .fail
 *     ldrh f0; bl helper2(bit0, f0, 0); cmp #0; movgt #1; movle #0; pop
 *     .fail: mov r0, #0; pop
 */

struct F02200748_F2 {
    unsigned short bit0 : 1;
    unsigned short rest : 15;
};
struct F02200748_Self {
    unsigned short f0;
    struct F02200748_F2 f2;
};
extern int Ov002_CanRemoveFromGrave(unsigned int bit, unsigned int notbit);
extern int Ov002_CountListableCards(unsigned int bit, unsigned int f0, unsigned int z);

int func_ov002_02200658(struct F02200748_Self *self) {
    if (Ov002_CanRemoveFromGrave(self->f2.bit0, 1 - self->f2.bit0)) {
        return Ov002_CountListableCards(self->f2.bit0, self->f0, 0) > 0;
    }
    return 0;
}
