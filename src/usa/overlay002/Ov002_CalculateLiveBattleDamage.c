extern void Ov002_ComputeBattleDamage(int apply, int cached);

void Ov002_CalculateLiveBattleDamage(int apply) {
    Ov002_ComputeBattleDamage(apply, 0);
}
