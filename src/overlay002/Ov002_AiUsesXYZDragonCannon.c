/* Ov002_AiUsesXYZDragonCannon: two guard queries (predicated early-return, same
 * return value 0) then a tail-call. */
struct S02295d14 { short pad0; unsigned short bit0 : 1; unsigned short rest : 15; };
extern int Ov002_CountActiveCardsOf(int player, int code, int arg);
extern int func_ov002_02291248(struct S02295d14 *self, int arg1);

int Ov002_AiUsesXYZDragonCannon(struct S02295d14 *self, int arg1) {
    if (Ov002_CountActiveCardsOf(1 - self->bit0, 0x1614, -1) != 0) return 0;
    if (Ov002_CountActiveCardsOf(1 - self->bit0, 0x17c2, -1) != 0) return 0;
    return func_ov002_02291248(self, arg1);
}
