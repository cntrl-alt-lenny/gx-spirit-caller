struct Self0 { unsigned short f0; unsigned short bit0 : 1; unsigned short _r : 15; };
extern int Ov002_CountFaceUpMonstersWhere(int bit0, void *fn);
extern int Card_IsNormalMonster(int arg0);
extern int func_ov002_02280980(int bit0);
extern int func_ov002_02291160(struct Self0 *self, int arg1);

int Ov002_AiUsesDustBarrier(struct Self0 *self, int arg1) {
    if (Ov002_CountFaceUpMonstersWhere(self->bit0, Card_IsNormalMonster) == 0) return 0;
    if (func_ov002_02280980(self->bit0) <= 0) return 0;
    return func_ov002_02291160(self, arg1);
}
