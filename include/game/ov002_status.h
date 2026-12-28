#ifndef GAME_OV002_STATUS_H_
#define GAME_OV002_STATUS_H_

/* Same 0x6c bytes as Ov002DuelStatus. The portrait and phase loaders include
 * a different definition of u32, so this view uses only built-in types. */
typedef struct Ov002StatusPanel {
    int enabled, visible, slide, turnPlayer;
    int phase, previousPhase, tick, playerScale, phaseScale;
    int lifePoints[2];          /* 0x24 */
    int portraitIds[2], expressions[2], expressionTicks[2];
    int remaining[2];           /* 0x44, counted towards zero in steps of at most 100 */
    int change[2];              /* signed amount drawn over the field */
    int changeTimer, changeMode, pause;
    int showBattleValues, promptHidden, resultBanner;
} Ov002StatusPanel;

typedef struct {
    unsigned int attr;
    unsigned short tile, pad6;
} Ov002StatusSprite;

typedef struct {
    void *file;
    int unk4, unk8, offset;
    short unk10, unk12;
    unsigned short flags;
    char pad16[0x12];
} Ov002StatusLoad;

enum { LIFE_BATTLE = 4, LIFE_SET_TOTAL = 5, LIFE_COUNT_START = 128 };
enum { EXPRESSION_TICKS = 60, STATUS_SLIDE_END = 4 };

/* Path components for the six phases. */
typedef struct {
    const char *names[6];
} PhaseNames;

extern const PhaseNames gOv002_StatusPhaseNames, gOv002_PhaseLabelNames;

#endif /* GAME_OV002_STATUS_H_ */
