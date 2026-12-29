#ifndef GAME_OV002_VIEW_H_
#define GAME_OV002_VIEW_H_

#include "ov002_markers.h"
#include "ov002_status.h"
#include "ov002_banner.h"

typedef struct {
    unsigned int w0, w1, w2, w3;
} Ov002Transform;

/* The status panel and the card text take turns using the main display. */
typedef struct {
    int index;
    union { int stepFrame; unsigned int fadeStep; };
    char pad8[0x80];
    Ov002Transform mainBg2, mainBg3, subBg2, subBg3; /* 0x88 */
    int cardText, usedSpiritCard, inputState, inputDelay, music, clock;
} Ov002Scene;

typedef struct Ov002CardText {
    struct Script *script;
    u32 pictureOffset, paletteOffset;
} Ov002CardText;

typedef struct Ov002DuelStatus {
    union {
        Ov002StatusPanel panel;
        struct {
            int enabled, visible, slide, turnPlayer;
            int phase, previousPhase, tick, playerScale, phaseScale;
            int lifePoints[2];
            char pad2C[8];
            int expressions[2];
            int expressionTicks[2], remaining[2], change[2];
            int changeTimer, changeMode;
            char pad5C[4];
            int showBattleValues, promptHidden, resultBanner;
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
            int markFade;
            char pad5C4[0x24];
            int linkTimer;
            char pad5EC[0x2c];
            int unusable, attackerMask;
            int arrowState, arrowProgress;
            int attacker, attackerSlot, target, targetSlot;
        };
    };
} Ov002BoardView;

/* The label 0x500 bytes into the board, used for selections and slot relations. */
typedef struct {
    char pad0[0x90];
    Ov002Selection cursor, requested;
    char pad94[0x58];
    u16 relations[2][11];
} Ov002BoardSelection;

extern Ov002BoardView gOv002_BoardView;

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
            int opening, current, changed, labelWidth, hover, count, pressed, timer;
        };
    };
} Ov002ActionMenu;              /* 0x48 */

extern Ov002Scene gOv002_DuelScene;
extern Ov002Banner gOv002_DuelBanner;
extern Ov002ActionMenu gOv002_ActionMenu;
extern Ov002DuelStatus gOv002_DuelStatus;
extern Ov002CardText gOv002_CardTextView;

int Ov002_AcquireActionButtonTiles(Ov002ButtonPanel *menu, int action);
void Ov002_BuildActionMenu(Ov002ActionMenu *menu, int mask);
void Ov002_CancelFieldSelection(Ov002ActionMenu *obj);
void Ov002_ConfirmFieldSelection(Ov002ActionMenu *menu);
void Ov002_DrawActionLabel(Ov002ButtonPanel *self);
void Ov002_DrawActionMenu(Ov002ButtonPanel *menu);
void Ov002_DrawAttackArrows(Ov002BoardView *board);
void Ov002_DrawBoard(void *board);
void Ov002_DrawCardText(Ov002CardText *view);
void Ov002_DrawDuelTimers(void *unusedBoard);
void Ov002_EnableDuelStatus(Ov002DuelStatus *status, int enabled);
void Ov002_HideDuelStatus(void);
int Ov002_HitTestActionMenu(Ov002ActionMenu *menu, int x, int y);
int Ov002_HitTestBoardButtons(Ov002ActionMenu *menu, int x, int y);
void Ov002_InitActionMenu(Ov002ButtonPanel *self);
void Ov002_InitCardTextView(Ov002CardText *view);
void Ov002_InitDuelStatus(Ov002DuelStatus *status);
int Ov002_IsBoardBusy(Ov002BoardView *board);
int Ov002_IsDuelStatusBusy(Ov002DuelStatus *status);
void Ov002_LoadActionButtonTiles(struct Ov002ButtonPanel *unused, int slot, int action);
void Ov002_LoadDuelField(void *board);
void Ov002_LoadFieldSpellBackground(struct Ov002BoardView *unusedBoard, int fieldIdOrIndex);
void Ov002_LoadOpponentWaitIcon(struct Ov002BoardView *unusedBoard);
void Ov002_LoadSelectionCursor(struct Ov002BoardView *unused0);
int Ov002_OpenActionMenu(Ov002ActionMenu *self, int selectFirst);
void Ov002_PressActionButton(Ov002ActionMenu *menu, int button);
void Ov002_SetActionMenuActive(Ov002ActionMenu *menu, u16 active);
void Ov002_SetActionMenuEntry(Ov002ActionMenu *menu, int button, int action);
void Ov002_SetCardTextView(int showText);
void Ov002_SetCardTextVisible(Ov002CardText *view, int visible);
void Ov002_SetDuelStatusVisible(Ov002DuelStatus *status, int visible);
void Ov002_SetStatusPhase(Ov002DuelStatus *status, int player, int phase);
void Ov002_ShowCardTextForId(Ov002CardText *view, int cardId);
void Ov002_StartActionButtonDelay(Ov002ActionMenu *obj, int button);
void Ov002_StartAttackArrow(Ov002BoardView *board, int target, int targetSlot);
void Ov002_ToggleCardText(Ov002ActionMenu *menu);
void Ov002_UpdateActionMenu(Ov002ActionMenu *menu);
void Ov002_UpdateBoard(Ov002BoardView *board);
void Ov002_UpdateCardText(Ov002CardText *view);

#endif /* GAME_OV002_VIEW_H_ */
