/* Ov002_ResolveMonsterReborn: bail if Ov002_CountActiveCards(0x12FB) is positive, else run
 * 0220e650(arg0). */
extern int Ov002_CountActiveCards(int id);
extern int Ov002_TrySummonSingleGraveTarget(void *self);

int Ov002_ResolveMonsterReborn(void *arg0) {
    if (Ov002_CountActiveCards(0x12FB) > 0)
        return 0;
    Ov002_TrySummonSingleGraveTarget(arg0);
    return 0;
}
