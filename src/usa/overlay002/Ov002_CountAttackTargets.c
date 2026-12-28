extern int Ov002_CanAttackMonster(int player, int slot, int targetPlayer, int targetSlot,
        int checkRestrictions);

int Ov002_CountAttackTargets(int a, int b) {
    int i;
    int count = 0;
    for (i = 0; i <= 4; i++) {
        if (Ov002_CanAttackMonster(a, b, 1 - a, i, 1) != 0) {
            count++;
        }
    }
    return count;
}
