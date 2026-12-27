extern void Ov002_ComputeBattleStats(int apply, int cached);

void Ov002_RefreshBattleStats(int apply) {
    Ov002_ComputeBattleStats(apply, 0);
}
