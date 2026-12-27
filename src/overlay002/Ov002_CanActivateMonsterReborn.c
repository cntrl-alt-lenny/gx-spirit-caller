/* Skip Ov002_CanActivateSpecialSummonFromList while card 0x12fb is active. */
extern int Ov002_CountActiveCards(int id);
extern int Ov002_CanActivateSpecialSummonFromList(void *effect, int arg1);

int Ov002_CanActivateMonsterReborn(void *arg0, int arg1) {
    if (Ov002_CountActiveCards(0x12FB) > 0)
        return 0;
    return Ov002_CanActivateSpecialSummonFromList(arg0, arg1);
}
