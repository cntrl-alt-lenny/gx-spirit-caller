extern unsigned int gSave_DuelBonusSeenBits[];

void Ov002_MarkDuelBonusSeen(int bonus) {
    unsigned int *seen;
    int word;

    if (bonus <= 7) {
        return;
    }
    seen = gSave_DuelBonusSeenBits;
    word = bonus / 0x20;
    seen[word] = seen[word] | (1u << (bonus % 0x20));
}
