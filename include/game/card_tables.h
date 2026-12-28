#ifndef GAME_CARD_TABLES_H_
#define GAME_CARD_TABLES_H_

extern const int gCardTableLength;
extern const int gCardGenreDisplayOrder[34];
extern const short gCardGenrePictureNumbers[34];
extern int gMiniMonsterCount;

typedef struct {
    short tiers[3][10];
} PresentCardEntry;
extern const PresentCardEntry gDuelistGiftCards[71];

typedef struct {
    int values[20];
} PageFrames;

typedef struct {
    PageFrames frames;
    const char *types[21];
} FramesAndTypes;
extern const FramesAndTypes gCardTextPageFramesAndTypes;

typedef struct {
    unsigned short id, fieldKind;
} FieldSpellKind;
extern int gFieldSpellCount;
extern FieldSpellKind gFieldSpellKinds[31];

#endif
