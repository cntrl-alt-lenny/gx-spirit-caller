extern int Ov002_CountFreeMonsterZonesFor(void *a, int i);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_CountListableCards(int player, unsigned short card, int filter);

int Ov002_CanActivateDimensionFusion(void *a) {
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
