#ifndef GAME_OV002_ANIMATION_H_
#define GAME_OV002_ANIMATION_H_

#include "ov002_view.h"
#include "ov002_screen.h"
#include "ov002_field.h"

extern short gOv002_AttackSoundTicksAtStart[2];

enum { EFFECT_RECOVERY_TICKS = 12, BATTLE_SOUND_ROWS = 18 };

typedef struct {
    char path[32];
    int cardId, flags;
} Ov002Picture;

typedef struct {
    short kind, effectId, sounds[3];
    short padA;
    short *ticks[3];             /* Negative terminator, one list per strength. */
} Ov002AttackAnimation;           /* 0x18 */

typedef struct Ov002EffectPoint {
    int x, y, z;
} Ov002EffectPoint;

/* InitDuelEffects clears 0xd74 bytes. StartDuelEffect sets the mode and argument
 * and resets the step and frame before UpdateDuelEffects starts polling. */
typedef struct Ov002Animation {
    struct Script *main, *sub;
    void *cutIn, *supports;
    int tick;
    Ov002Picture entries[46], stats[10], battle[2], effects[6], preview[3], extra[2];
    char names[10][32];
    int ids[3], pending[3];
    int shownId, pendingId, detailFlags;
    union { int unkC40, closeUpTicks; };
    union { int unkC44, faceUpView; };
    int fadeOtherStatsOnDetailSide;
    int fieldSoundCard, soundDelay;
    int mode;                    /* 0xc54 */
    union {
        int argument;
        u32 packed;
    };
    int cardId, step, timer;
    Ov002BoardLocation selected, from, to, previous, detail, cursor, current[2], last[2];
    char padC7C[4];
    Ov002EffectPoint position, start, end;
    int fieldKind, unkCA8, unkCAC;
    int materialIds[5], nextMaterial;
    int recovery, hideTicks, hideCardTicks, moveDelay, cursorDelay;
    int shuffleProgress, shufflePlayer, monsterMask, monsterPlayer, hideMonsters;
    int outsideBoard;
    union { int unkCF4, hideDetail; };
    int sameZone, cycleMaterials;
    int visible[3], counterKind, unkD10, popupId, popupActive, showPopup, hasPopup;
    int showDetail;
    union { int unkD28, signalSummon; };   /* Consumed as script bit 14. */
    union { int unkD2C, focusSummon; };
    int created;
    union { int unkD34, signalMaterial; }; /* Consumed as script bit 15. */
    int revealed;
    int battleActive, returnHit, waiting, hit[2];
    struct Script *tasks[2];              /* 0xd50 */
    int taskIndex, effect[2], strength[2], sound[2];
} Ov002Animation;

extern Ov002Animation gOv002_DuelEffects;
extern Ov002AttackAnimation gOv002_AttackAnimations[];

#endif /* GAME_OV002_ANIMATION_H_ */
