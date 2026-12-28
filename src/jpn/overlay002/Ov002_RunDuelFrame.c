#include "../game/ov002_view.h"
#include "../game/ov002_markers.h"
#include <nnsys/g2d.h>

typedef unsigned int u32;
typedef unsigned short u16;
typedef struct {
    int index;
    u16 first, last, previous, other, pad0c, saved;
    int pad10, active;
} State;
typedef struct { char pad[0x30]; int catchUp; int gap; int count; } Duel;
extern Duel gSharedState;
extern int gOv002_SmallCardCache[], gOv002_PhaseBar[];
extern char gOv002_Dialog[];
extern Ov002BoardMarkers gOv002_BoardView;
extern char gOv002_CardInfo[];
extern char gOv002_DuelEffects[];
extern Ov002SpriteEffect gOv002_SpriteEffects[];
extern State gOv002_DuelSpriteOamManager, gOv002_BoardOamManager;
extern u32 gDepthBufferW, gManualSort;
extern void Ov002_UpdateDuelTimers(void);
extern void Keys_Update(void), Touch_Update(void);
extern void Ov002_AgeSmallCardPictures(int *cache);
extern void Ov002_UpdateDuelBanner(Ov002Banner *banner);
extern void Ov002_UpdateDialog(void *dialog);
extern void Ov002_UpdatePhaseBar(void *bar);
extern void Ov002_UpdateBoard(void *board);
extern void Ov002_UpdateActionMenu(Ov002ActionMenu *menu);
extern void Ov002_UpdateCardInfoStub(void *p);
extern void Ov002_UpdateDuelStatus(void *self);
extern void Ov002_UpdateCardText(Ov002CardText *view);
extern void Ov002_UpdateDuelEffects(void *self);
extern void Ov002_UpdateSpriteEffects(Ov002SpriteEffect *slot);
extern int ScriptPlayer_Update(void), ScriptPlayer_Draw(void);
extern void Object3d_Update(void), Object3d_Draw(void);
extern int Ov002_RunDuelStep(void);
extern void Ov002_DrawBoardTimersAndWaitIcon(Ov002BoardMarkers *board);
extern void Ov002_DrawDuelBanner(Ov002Banner *banner);
extern void Ov002_DrawDialog(void *dialog);
extern void Ov002_DrawActionMenu(void *menu);
extern void Ov002_DrawBoard(void *board);
extern void Ov002_DrawPhaseBar(int *bar);
extern void Ov002_DrawCardInfo(void *info);
extern void Ov002_DrawDuelStatus(void *self);
extern void Ov002_DrawCardText(Ov002CardText *view);
extern void Ov002_DrawDuelEffectsStub(void *p);
extern void Ov002_DrawSpriteEffectsStub(void *p);
extern int Sound_GetCurrentMusic(void);

/* Catch up by at most four extra updates. Draw just once after the last step. */
int Ov002_RunDuelFrame(void) {
    int result, i;

    Ov002_UpdateDuelTimers();
    for (i = 0; i <= (gSharedState.catchUp < 4 ? gSharedState.catchUp : 4); i++) {
        if (i > 0) {
            Keys_Update();
            Touch_Update();
            gSharedState.count++;
        }
        if (gOv002_DuelScene.inputDelay != 0) {
            gOv002_DuelScene.inputDelay--;
        }
        Ov002_AgeSmallCardPictures(gOv002_SmallCardCache);
        Ov002_UpdateDuelBanner(&gOv002_DuelBanner);
        Ov002_UpdateDialog(gOv002_Dialog);
        Ov002_UpdatePhaseBar(gOv002_PhaseBar);
        Ov002_UpdateBoard(&gOv002_BoardView);
        Ov002_UpdateActionMenu(&gOv002_ActionMenu);
        Ov002_UpdateCardInfoStub(gOv002_CardInfo);
        Ov002_UpdateDuelStatus(&gOv002_DuelStatus);
        Ov002_UpdateCardText(&gOv002_CardTextView);
        Ov002_UpdateDuelEffects(gOv002_DuelEffects);
        Ov002_UpdateSpriteEffects(gOv002_SpriteEffects);
        ScriptPlayer_Update();
        Object3d_Update();
        result = Ov002_RunDuelStep();
        if (result != 0) {
            break;
        }
    }
    Ov002_DrawBoardTimersAndWaitIcon(&gOv002_BoardView);
    Ov002_DrawDuelBanner(&gOv002_DuelBanner);
    Ov002_DrawDialog(gOv002_Dialog);
    Ov002_DrawActionMenu(&gOv002_ActionMenu);
    Ov002_DrawBoard(&gOv002_BoardView);
    Ov002_DrawPhaseBar(gOv002_PhaseBar);
    Ov002_DrawCardInfo(gOv002_CardInfo);
    Ov002_DrawDuelStatus(&gOv002_DuelStatus);
    Ov002_DrawCardText(&gOv002_CardTextView);
    Ov002_DrawDuelEffectsStub(gOv002_DuelEffects);
    Ov002_DrawSpriteEffectsStub(gOv002_SpriteEffects);
    ScriptPlayer_Draw();
    Object3d_Draw();
    NNS_G2dApplyOamManagerToHW(&gOv002_DuelSpriteOamManager);
    NNS_G2dApplyOamManagerToHW(&gOv002_BoardOamManager);
    NNS_G2dResetOamManagerBuffer(&gOv002_DuelSpriteOamManager);
    NNS_G2dResetOamManagerBuffer(&gOv002_BoardOamManager);
    *(volatile u32 *)0x04000540 = (gDepthBufferW << 1) | gManualSort;
    if (result) {
        return Sound_GetCurrentMusic() < 42;
    }
    return 0;
}
