/* Ov002_FitsSameSideAlternateMonster: guard c<5, guard b==(Ov002_GetTargetSlot(a,0)&0xff),
 * then forward (a,b,c) to Ov002_IsAlternateEffectTarget. */

struct node;
extern unsigned short Ov002_GetTargetSlot(struct node *node, int idx);
extern int Ov002_IsAlternateEffectTarget(void *a, int player, int idx);

int Ov002_FitsSameSideAlternateMonster(void *a, int b, int c) {
    if (c >= 5) return 0;
    if (b != (Ov002_GetTargetSlot(a, 0) & 0xff)) return 0;
    return Ov002_IsAlternateEffectTarget(a, b, c);
}
