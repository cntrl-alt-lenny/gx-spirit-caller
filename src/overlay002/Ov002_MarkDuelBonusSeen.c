extern unsigned int data_021064a8[];

void Ov002_MarkDuelBonusSeen(int bonus) {
    unsigned int *seen;
    int word;

    if (bonus <= 7) {
        return;
    }
    seen = data_021064a8;
    word = bonus / 0x20;
    seen[word] = seen[word] | (1u << (bonus % 0x20));
}
