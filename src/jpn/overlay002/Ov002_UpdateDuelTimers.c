struct Ov002BoardMarkers;
struct Ov002Dialog;
#include "../game/ov002_turn.h"
#include "../game/ov002_view.h"

enum { FRAMES_PER_SECOND = 60, WARNING_FRAMES = 21 * FRAMES_PER_SECOND };

/* The part of SharedState that is used here. */
typedef struct {
    char pad0[0x30];
    int extraFrames;                /* to catch up after a slow frame */
    char pad34[0xb7c];
    int timedDuel;                  /* 0xbb0 */
    int timeLimit;                  /* 0xbb4: frames left, 1 when time is up, -1 for none */
} TimerSettings;

extern TimerSettings gSharedState;
extern struct Ov002Dialog gOv002_Dialog;
extern Ov002BoardView gOv002_BoardView;
extern int Ov002_IsDialogBlocking(struct Ov002Dialog *dialog);
extern void Ov002_RequestDialogClose(struct Ov002Dialog *dialog);
extern int Ov002_IsWaitingForPlayer(int player);
extern void Ov002_ClearSelectionAction(void);
extern void Ov002_ClearSelectableMasks(struct Ov002BoardMarkers *board);
extern void Ov002_EndDuelWithPlayerLoss(int loser);
struct SoundEntry;
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern void Ov002_MarkDuelTimeUp(void);

static inline long isStatusNegative(void) {
    return gOv002_DuelStatus.unk3C < 0;
}

/* Runs the turn clock, which is set at the start of the duel and of each turn, and the one for the
 * whole duel. The turn clock stands still at times (Ov002_IsWaitingForPlayer). When it ends, the local
 * player loses, or only the dialogue closes if the status value is negative. */
void Ov002_UpdateDuelTimers(void) {
    int elapsed = gSharedState.extraFrames + 1;

    if (gSharedState.timedDuel == 0) {
        return;
    }
    if (isStatusNegative() != 0) {
        if (Ov002_IsDialogBlocking(&gOv002_Dialog) != 0) {
            if (gOv002_DuelScene.clock > 0) {
                gOv002_DuelScene.clock -= elapsed;
                if (gOv002_DuelScene.clock <= 0) {
                    Ov002_RequestDialogClose(&gOv002_Dialog);
                    gOv002_DuelScene.inputDelay = gOv002_DuelScene.inputDelay < 1 ? 1 :
                            gOv002_DuelScene.inputDelay;
                    gOv002_DuelScene.clock = 0;
                }
            }
        }
        return;
    }
    if (Ov002_IsWaitingForPlayer(DUEL_INFO.localPlayer) != 0 && gOv002_DuelScene.clock > 0) {
        gOv002_DuelScene.clock -= elapsed;
        if (gOv002_DuelScene.clock <= 0) {
            if (DUEL.selectionKind != 0) {
                Ov002_ClearSelectionAction();
            }
            if (Ov002_IsDialogBlocking(&gOv002_Dialog) != 0) {
                Ov002_RequestDialogClose(&gOv002_Dialog);
            }
            Ov002_ClearSelectableMasks(&gOv002_BoardView.markers);
            gOv002_DuelScene.inputDelay = gOv002_DuelScene.inputDelay < 1 ? 1 :
                    gOv002_DuelScene.inputDelay;
            Ov002_EndDuelWithPlayerLoss(DUEL_INFO.localPlayer);
            gOv002_DuelScene.clock = 0;
        }
        /* A sound for each second near the end. */
        if (gOv002_DuelScene.clock < WARNING_FRAMES &&
                gOv002_DuelScene.clock / FRAMES_PER_SECOND !=
                (gOv002_DuelScene.clock + elapsed) / FRAMES_PER_SECOND) {
            Sound_PlayEffect(142, -1, 0, 1);
        }
    }
    if (gSharedState.timeLimit > 1) {
        gSharedState.timeLimit -= elapsed;
        if (gSharedState.timeLimit <= 1) {
            gSharedState.timeLimit = 1;
            gOv002_DuelScene.inputDelay = gOv002_DuelScene.inputDelay < 1 ? 1 :
                    gOv002_DuelScene.inputDelay;
            Ov002_MarkDuelTimeUp();
        }
    }
}
