/* func_ov002_02296428: (1-self->b0) picks a per-player row for a
 * threshold guard; a function-pointer literal (Card_IsArchfiend) is loaded
 * but never reassigned before the final bl -- an implicit 2nd argument. */
struct Ov002Self { unsigned short f0; unsigned short b0 : 1; };
extern char data_ov002_022cf16c[];
extern int Ov002_CanStillEnterBattlePhase(int flag);
extern int Ov002_CountFaceUpMonstersWhere(int a, void *fn);
extern int Card_IsArchfiend(int x);

int func_ov002_02296428(struct Ov002Self *self) {
    int idx = ((1 - self->b0) & 1) * 0x868;
    if (*(int *)(data_ov002_022cf16c + idx) > 0x7d0)
        return 0;
    if (Ov002_CanStillEnterBattlePhase(self->b0) == 0)
        return 0;
    return Ov002_CountFaceUpMonstersWhere(self->b0, (void *)Card_IsArchfiend) >= 2;
}
