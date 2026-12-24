/* Ov002_CanActivateMonsterRelief: family 3 sibling. */
extern int func_ov002_022015cc(int self, int arg);
extern int func_ov002_021ff37c(int self, int arg);

int Ov002_CanActivateMonsterRelief(int self, int arg) {
    if (func_ov002_022015cc(self, arg) == 0) return 0;
    return func_ov002_021ff37c(self, arg) != 0;
}
