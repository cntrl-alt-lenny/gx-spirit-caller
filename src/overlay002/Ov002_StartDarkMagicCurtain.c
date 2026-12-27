/* Ov002_StartDarkMagicCurtain: C-42 — 2-helper sequence with same args.
 *
 *   push {r3, r4, r5, lr}
 *   mov r5, r0; mov r4, r1
 *   bl helper1(self, arg1)
 *   mov r0, r5; mov r1, r4
 *   bl helper2(self, arg1)
 *   pop
 */

extern int func_ov002_021f609c(void *effect);
extern int Ov002_StartPayLifePoints(void *effect, void *arg1);

int Ov002_StartDarkMagicCurtain(void *self, void *arg1) {
    func_ov002_021f609c(self);
    return Ov002_StartPayLifePoints(self, arg1);
}
