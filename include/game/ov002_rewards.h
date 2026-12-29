#ifndef GAME_OV002_REWARDS_H_
#define GAME_OV002_REWARDS_H_

enum {
    RESULT_PLAYER_EXP = 1, RESULT_SPIRIT_EXP = 2,
    RESULT_NEW_BONUSES = 116, RESULT_POINTS = 117,
    RESULT_CONTINUATION = 0x8000, RESULT_CACHE_START = 96,
    RESULT_WINDOW_HEIGHT = 104, RESULT_ROW_HEIGHT = 16
};

/* Result mode reuses the dialogue. The last 16 entries cache the rows in BG2. */
typedef struct Ov002Rewards {
    int active, mode;
    unsigned int levelsGained;
    char padC[0x14];
    int held, rowCount, scroll, previousScroll;
    char pad30[8];
    int fade, scrollable;
    char pad40[12];
    int stage, remaining, delay, total, headingWidth;
    char pad60[0x34];
    unsigned short rows[RESULT_CACHE_START + 16];
} Ov002Rewards;

int Ov002_CalculateDuelBonus(int bonus);
void Ov002_DrawDuelResults(Ov002Rewards *self);
int Ov002_DrawResultLabelTiles(char *text, unsigned int tileOffset, int size);
int Ov002_DrawResultRow(Ov002Rewards *rewards, int row, int line);
int Ov002_EvaluatePlayerWinResult(int player);
int Ov002_GetDuelBonusCount(int bonus);
int Ov002_GetResultAmount(Ov002Rewards *p, int kind);
void Ov002_InitDuelResults(Ov002Rewards *rewards);
int Ov002_IsDuelBonusCardKnown(int cardId);
int Ov002_IsNewDuelBonus(int bonus);
void Ov002_MarkDuelBonusSeen(int bonus);
void Ov002_UpdateDuelResults(Ov002Rewards *p);

#endif /* GAME_OV002_REWARDS_H_ */
