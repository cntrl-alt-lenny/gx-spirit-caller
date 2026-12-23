typedef struct {
    unsigned short experience;
    unsigned short unk2;
} Level;

extern const Level data_020b4bd4[];

/* How much experience the player needs for the level after this one; 0 for the highest, 99. */
unsigned int Player_GetNextLevelExp(int level) {
    if (level == 0) {
        return 0;
    }
    if (level >= 99) {
        return 0;
    }
    return data_020b4bd4[level - 1].experience;
}
