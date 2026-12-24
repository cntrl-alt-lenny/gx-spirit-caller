/* Ov002_AiUsesInsectBarrier: C-39 — if pre(self) is set and
 * helper(1-bit0, 0xa) > 0, return 1; else 0 (inverted polarity). */
typedef unsigned short u16;
struct S022921a0 { u16 f0; u16 bit0:1; u16 rest:15; };
extern int func_ov002_02291160(struct S022921a0 *self, int);
extern int Ov002_CountFaceUpMonstersOfType(int player, int attr);
int Ov002_AiUsesInsectBarrier(struct S022921a0 *self, int arg1) {
    if (func_ov002_02291160(self, arg1) != 0) {
        if (Ov002_CountFaceUpMonstersOfType(1 - self->bit0, 0xa) > 0) return 1;
    }
    return 0;
}
