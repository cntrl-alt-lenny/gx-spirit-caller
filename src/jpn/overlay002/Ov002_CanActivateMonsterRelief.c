/* Ov002_CanActivateMonsterRelief: family 3 sibling. */
extern int Ov002_CanActivateOnOpposingAttack(int effect, int arg);
extern int Ov002_CanActivateSummonFromHandList(int effect, int context);

int Ov002_CanActivateMonsterRelief(int self, int arg) {
    if (Ov002_CanActivateOnOpposingAttack(self, arg) == 0) return 0;
    return Ov002_CanActivateSummonFromHandList(self, arg) != 0;
}
