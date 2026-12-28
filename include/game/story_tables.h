#ifndef GAME_STORY_TABLES_H_
#define GAME_STORY_TABLES_H_

extern const unsigned char gStoryChapterPartLimits[64];
extern const short gDeckByPersonPhase[87][8];
extern const unsigned short gRecipeDeckNumbers[33];
extern const unsigned short gDeckPersonLists[92];
extern const unsigned short gRecipeNumberByPerson[87];
/* Each mode gives -1, a callback address or a scene index. The code reloads each use. */
extern volatile int gSceneModeTargets[58];
extern char gDefaultOwnerNameJapanese[4];

typedef struct {
    unsigned short experience, baseResultAmount;
} Level;
extern const Level gPlayerLevelTable[99];

typedef struct {
    int v[8];
} Thresholds;
extern const Thresholds gDeckChapterTierThresholds;

#endif
