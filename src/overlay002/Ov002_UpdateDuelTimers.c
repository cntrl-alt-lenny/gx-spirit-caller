#include "game/ov002_view.h"

typedef struct { char pad[0x30]; int elapsed; char gap[0xb7c]; int active, timer; } Duel;
extern Duel gSharedState;
extern struct { int a, player; } data_ov002_022cd73c;
extern struct { char pad[0xd48]; int active; } data_ov002_022d016c;
extern int data_ov002_022d11bc[];
extern char data_ov002_022d1410[];
extern int Ov002_IsDialogBlocking(int *dialog);
extern void Ov002_RequestDialogClose(void *dialog);
extern int func_ov002_021ca6f8(int idx);
extern void Ov002_ClearSelectionAction(void);
extern void Ov002_ClearSelectableMasks(void *board);
extern void Ov002_EndDuelWithPlayerLoss(int loser);
extern int Sound_PlayEffect(int sound, int slot, int value, int flags);
extern void Ov002_MarkDuelTimeUp(void);

static inline long is_negative(void) {
    return data_ov002_022d1af8.unk3C < 0;
}

void Ov002_UpdateDuelTimers(void) {
    int elapsed = gSharedState.elapsed + 1;

    if (gSharedState.active == 0) {
        return;
    }
    if (is_negative() != 0) {
        if (Ov002_IsDialogBlocking(data_ov002_022d11bc) != 0) {
            if (data_ov002_022d0f2c.clock > 0) {
                data_ov002_022d0f2c.clock -= elapsed;
                if (data_ov002_022d0f2c.clock <= 0) {
                    Ov002_RequestDialogClose(data_ov002_022d11bc);
                    data_ov002_022d0f2c.inputDelay = data_ov002_022d0f2c.inputDelay < 1 ? 1 :
                            data_ov002_022d0f2c.inputDelay;
                    data_ov002_022d0f2c.clock = 0;
                }
            }
        }
        return;
    }
    if (func_ov002_021ca6f8(data_ov002_022cd73c.player) != 0 && data_ov002_022d0f2c.clock > 0) {
        data_ov002_022d0f2c.clock -= elapsed;
        if (data_ov002_022d0f2c.clock <= 0) {
            if (data_ov002_022d016c.active != 0) {
                Ov002_ClearSelectionAction();
            }
            if (Ov002_IsDialogBlocking(data_ov002_022d11bc) != 0) {
                Ov002_RequestDialogClose(data_ov002_022d11bc);
            }
            Ov002_ClearSelectableMasks(data_ov002_022d1410);
            data_ov002_022d0f2c.inputDelay = data_ov002_022d0f2c.inputDelay < 1 ? 1 :
                    data_ov002_022d0f2c.inputDelay;
            Ov002_EndDuelWithPlayerLoss(data_ov002_022cd73c.player);
            data_ov002_022d0f2c.clock = 0;
        }
        if (data_ov002_022d0f2c.clock < 1260 && data_ov002_022d0f2c.clock /
                60 != (data_ov002_022d0f2c.clock + elapsed) / 60) {
            Sound_PlayEffect(142, -1, 0, 1);
        }
    }
    if (gSharedState.timer > 1) {
        gSharedState.timer -= elapsed;
        if (gSharedState.timer <= 1) {
            gSharedState.timer = 1;
            data_ov002_022d0f2c.inputDelay = data_ov002_022d0f2c.inputDelay < 1 ? 1 :
                    data_ov002_022d0f2c.inputDelay;
            Ov002_MarkDuelTimeUp();
        }
    }
}
