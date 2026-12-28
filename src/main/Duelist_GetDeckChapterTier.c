typedef struct {
    int v[8];
} Thresholds;

extern const Thresholds gDeckChapterTierThresholds;

int Duelist_GetDeckChapterTier(int chapter) {
    Thresholds thresholds = gDeckChapterTierThresholds;
    int phase = 0;

    if (chapter < thresholds.v[0]) {
        return 0;
    }
    do {
        phase++;
    } while (chapter >= thresholds.v[phase]);
    return phase;
}
