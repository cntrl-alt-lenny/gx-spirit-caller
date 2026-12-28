extern int Ov002_CountFreeMonsterZonesFor(const void *unusedEffect, int player);
extern int Ov002_CanSpecialSummon(int player);
extern int Ov002_CountListableCards(int player, int card, int filter);

struct Ov002Effect;
int Ov002_CanActivateDimensionFusion(struct Ov002Effect *a) {
    int i;
    for (i = 0; i < 2; i++) {
        if (Ov002_CountFreeMonsterZonesFor(a, i) == 0) {
            continue;
        }
        if (Ov002_CanSpecialSummon(i) == 0) {
            continue;
        }
        if (Ov002_CountListableCards(i, *(unsigned short *)a, 0) != 0) {
            return 1;
        }
    }
    return 0;
}
