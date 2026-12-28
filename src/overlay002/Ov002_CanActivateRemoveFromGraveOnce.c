/* Ov002_CanActivateRemoveFromGraveOnce: null-check + bit-check + tail-call (E5 chain).
 *
 * Orig (0x4c):
 *   push {r3, r4, r5, lr}; mov r5, r0; mov r4, r1
 *   bl helper1(self); cmp #0; moveq #0; popeq    ; if (h1 == 0) return 0
 *   ldrh; lsl/lsr → bit0; mov r1, r0
 *   bl helper2(bit0, bit0); cmp #0; moveq #0; popeq
 *   mov r0, r5; mov r1, r4; bl helper3(self, arg1)  ; tail-call
 *   pop
 */

struct F02207204_F2 {
    unsigned short bit0 : 1;
    unsigned short rest : 15;
};
struct F02207204_Self {
    unsigned short pad0;
    struct F02207204_F2 f2;
};

struct Ov002Effect;
extern int Ov002_CanActivateOncePerTurn(struct F02207204_Self *effect, struct Ov002Effect *previous);
extern int Ov002_CanRemoveFromGrave(int a, int b);
extern int Ov002_CanActivateWithListableCard(struct F02207204_Self *effect, struct Ov002Effect *arg1);

int Ov002_CanActivateRemoveFromGraveOnce(struct F02207204_Self *self, struct Ov002Effect *arg1) {
    if (Ov002_CanActivateOncePerTurn(self, arg1) == 0) return 0;
    if (Ov002_CanRemoveFromGrave(self->f2.bit0, self->f2.bit0) == 0) return 0;
    return Ov002_CanActivateWithListableCard(self, arg1);
}
