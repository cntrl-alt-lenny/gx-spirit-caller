#ifndef GAME_OV002_VIEW_H_
#define GAME_OV002_VIEW_H_

#include "ov002_markers.h"
#include "game/ov002_status.h"
#include "game/ov002_banner.h"

/* The status panel and the card text take turns using the main display. */
typedef struct {
    char pad0[0xc8];
    int cardText, unkCC, inputState, inputDelay, music, clock;
} Ov002Scene;

typedef struct Ov002CardText {
    struct Script *script;
    u32 pictureOffset, paletteOffset;
} Ov002CardText;

typedef struct Ov002DuelStatus {
    union {
        Ov002StatusPanel panel;
        struct {
            int enabled, visible, unk8, turnPlayer;
            int phase, previousPhase, unk18, playerScale, phaseScale;
            int unk24, unk28;
            char pad2C[8];
            int expressions[2];
            int unk3C, unk40, unk44, unk48, unk4C, unk50, unk54, unk58;
            char pad5C[4];
            int unk60, promptHidden, resultBanner;
        };
    };
} Ov002DuelStatus;              /* 0x6c */

typedef union {
    u16 raw;
    Ov002BoardLocation location;
} Ov002Selection;

enum {
    ARROW_OFF, ARROW_ATTACKERS, ARROW_SELECTED, ARROW_AIM, ARROW_LAUNCH,
    ARROW_TURN_END = 128, ARROW_MOVE_END = 256
};

typedef struct Ov002BoardView {
    union {
        Ov002BoardMarkers markers;
        struct {
            Ov002BoardEntries entries;
            int previewTicks, missedTouch, tick, opponentWait;
            char pad588[8];
            Ov002Selection cursor, requested, previous; /* 0x590 */
            char pad596[2];
            int pressedAgain;
            char pad59C[0x24];
            int timer5C0;
            char pad5C4[0x24];
            int timer5E8;
            char pad5EC[0x2c];
            int unk618, attackerMask;
            int arrowState, arrowProgress;
            int attacker, attackerSlot, target, targetSlot;
        };
    };
} Ov002BoardView;

enum { ACTION_BUTTONS = 3, NO_ACTION_AREA = 31 };

/* Action menu with the three cached sprite keys and their ages exposed. */
typedef struct Ov002ButtonPanel {
    u16 active;
    Ov002Selection selection;
    int keys[ACTION_BUTTONS];
    u32 ages[ACTION_BUTTONS];
    int actions[ACTION_BUTTONS];
    int opening, current, changed, labelWidth;
    int hover, count, pressed, timer;
} Ov002ButtonPanel;

typedef struct Ov002ActionMenu {
    union {
        Ov002ButtonPanel buttons;
        struct {
            u16 active;
            Ov002Selection selection;
            char pad4[0x18];
            int actions[ACTION_BUTTONS]; /* 0x1c, negative for an empty button */
            int unk28, current, changed, unk34, hover, count, pressed, timer;
        };
    };
} Ov002ActionMenu;              /* 0x48 */

extern Ov002Scene gOv002_DuelScene;
extern Ov002Banner gOv002_DuelBanner;
extern Ov002ActionMenu gOv002_ActionMenu;
extern Ov002DuelStatus gOv002_DuelStatus;
extern Ov002CardText gOv002_CardTextView;

#endif /* GAME_OV002_VIEW_H_ */
