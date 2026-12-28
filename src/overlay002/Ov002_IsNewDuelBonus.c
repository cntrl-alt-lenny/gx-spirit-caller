extern int gSave_DuelBonusSeenBits[];

int Ov002_IsNewDuelBonus(int bonus) {
    if (bonus <= 7) {
        return 0;
    }
    if (bonus >= 0x70) {
        return 0;
    }
    return !(((unsigned)gSave_DuelBonusSeenBits[bonus / 32] >> (bonus % 32)) & 1);
}
