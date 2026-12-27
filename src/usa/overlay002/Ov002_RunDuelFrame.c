#include "../game/ov002_view.h"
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
extern int data_ov002_022d0f34[], data_ov002_022d1a04[];
extern char data_ov002_022d10dc[];
extern char data_ov002_022d1330[];
extern char data_ov002_022d1968[];
extern char data_ov002_022d1a9c[];
extern Ov002SpriteEffect data_ov002_022d281c[];
extern State data_ov002_022d0e9c, data_ov002_022d0eb8;
extern u32 gDepthBufferW, gManualSort;
extern void Ov002_UpdateDuelTimers(void);
extern void Keys_Update(void), Touch_Update(void);
extern void Ov002_AgeSmallCardPictures(int *cache);
extern void Ov002_UpdateDuelBanner(Ov002Banner *banner);
extern void Ov002_UpdateDialog(void *dialog);
extern void Ov002_UpdatePhaseBar(void *bar);
extern void Ov002_UpdateBoard(void *board);
extern void Ov002_UpdateActionMenu(void *menu);
extern void Ov002_UpdateCardInfoStub(void *p);
extern void Ov002_UpdateDuelStatus(void *self);
extern void Ov002_UpdateCardText(Ov002CardText *view);
extern void Ov002_UpdateDuelEffects(void *self);
extern void Ov002_UpdateSpriteEffects(Ov002SpriteEffect *slot);
extern int ScriptPlayer_Update(void), ScriptPlayer_Draw(void);
extern void Object3d_Update(void), Object3d_Draw(void);
extern int Ov002_RunDuelStep(void);
extern void Ov002_DrawBoardTimersAndWaitIcon(int board);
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
        if (data_ov002_022d0e4c.inputDelay != 0) {
            data_ov002_022d0e4c.inputDelay--;
        }
        Ov002_AgeSmallCardPictures(data_ov002_022d0f34);
        Ov002_UpdateDuelBanner(&data_ov002_022d1320);
        Ov002_UpdateDialog(data_ov002_022d10dc);
        Ov002_UpdatePhaseBar(data_ov002_022d1a04);
        Ov002_UpdateBoard(data_ov002_022d1330);
        Ov002_UpdateActionMenu(&data_ov002_022d19bc);
        Ov002_UpdateCardInfoStub(data_ov002_022d1968);
        Ov002_UpdateDuelStatus(&data_ov002_022d1a18);
        Ov002_UpdateCardText(&data_ov002_022d1a84);
        Ov002_UpdateDuelEffects(data_ov002_022d1a9c);
        Ov002_UpdateSpriteEffects(data_ov002_022d281c);
        ScriptPlayer_Update();
        Object3d_Update();
        result = Ov002_RunDuelStep();
        if (result != 0) {
            break;
        }
    }
    Ov002_DrawBoardTimersAndWaitIcon((int)data_ov002_022d1330);
    Ov002_DrawDuelBanner(&data_ov002_022d1320);
    Ov002_DrawDialog(data_ov002_022d10dc);
    Ov002_DrawActionMenu(&data_ov002_022d19bc);
    Ov002_DrawBoard(data_ov002_022d1330);
    Ov002_DrawPhaseBar(data_ov002_022d1a04);
    Ov002_DrawCardInfo(data_ov002_022d1968);
    Ov002_DrawDuelStatus(&data_ov002_022d1a18);
    Ov002_DrawCardText(&data_ov002_022d1a84);
    Ov002_DrawDuelEffectsStub(data_ov002_022d1a9c);
    Ov002_DrawSpriteEffectsStub(data_ov002_022d281c);
    ScriptPlayer_Draw();
    Object3d_Draw();
    NNS_G2dApplyOamManagerToHW(&data_ov002_022d0e9c);
    NNS_G2dApplyOamManagerToHW(&data_ov002_022d0eb8);
    NNS_G2dResetOamManagerBuffer(&data_ov002_022d0e9c);
    NNS_G2dResetOamManagerBuffer(&data_ov002_022d0eb8);
    *(volatile u32 *)0x04000540 = (gDepthBufferW << 1) | gManualSort;
    if (result) {
        return Sound_GetCurrentMusic() < 42;
    }
    return 0;
}
