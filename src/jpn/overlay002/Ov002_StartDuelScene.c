#include "../game/ov002_view.h"
#include "../game/scene2d.h"
#include "../game/ov002_animation.h"
#include "../game/ov002_buttons.h"
#include "../game/ov002_dialog.h"
#include "../game/ov002_markers.h"
#include "../game/ov002_status.h"
#include "../game/ov002_turn.h"

#define PLANES_AND_BACKDROP 0x3f

extern Ov002Animation gOv002_DuelEffects;
extern Ov002SmallCardCache gOv002_SmallCardCache;
extern Ov002BoardView gOv002_BoardView;
extern Ov002PhaseBar gOv002_PhaseBar;
extern Ov002Dialog gOv002_Dialog;
extern char gOv002_CardInfo[];
extern void Ov002_InitCardTextView(Ov002CardText *view);
extern void Ov002_InitDuelEffects(Ov002Animation *effects);
extern void Ov002_InitSpriteEffects(Ov002SpriteEffects *effects);
extern void Ov002_InitDuelStatus(Ov002DuelStatus *status);
extern int Ov002_LoadSmallCardBack(Ov002SmallCardCache *cache, const void *unused1, int unused2,
        int unused3);
extern void Ov002_InitDuelBanners(Ov002Banner *banner);
extern void Ov002_InitBoardView(Ov002BoardMarkers *board);
extern void Ov002_InitPhaseBar(Ov002PhaseBar *bar);
extern void Ov002_InitCardInfoGraphics(void *unused0);
extern void Ov002_InitActionMenu(Ov002ButtonPanel *self);
extern void Ov002_InitDialogGraphics(Ov002Dialog *dialog);
extern void Ov002_SetCardTextView(int showText);
extern int Puzzle_GetFile(int puzzle);
extern int Ov002_InitPuzzleDuel(char *script);
extern void *File_Load(const char *path, int alignment, int group);
extern void Task_InvokeLocked(void *block);
extern int Ov002_InitKind1Duel(void);
extern int Ov002_InitDuel(void);
extern void Ov002_LoadDuelField(void *board);
extern void Ov002_StartDuelBannerMode(Ov002Banner *banner, unsigned int mode, int index);
extern int Ov002_ChooseDuelMusic(void);

/* Sets up everything the duel shows, then the duel itself: a puzzle, an extra game of a match
 * (duelType 2) or an ordinary one. DUEL_INFO is a copy of gSharedState from random on, players and
 * decks included. At the end both screens are still black, and the banner for the round begins. */
int Ov002_StartDuelScene(void) {
    void *script;

    Copy32(&gSharedState.random, &DUEL_INFO, sizeof(DUEL_INFO));
    gOv002_DuelScene.inputState = 0;
    gOv002_DuelScene.inputDelay = gOv002_DuelScene.inputDelay < 4 ? 4 :
            gOv002_DuelScene.inputDelay;
    Ov002_InitCardTextView(&gOv002_CardTextView);
    Ov002_InitDuelEffects(&gOv002_DuelEffects);
    Ov002_InitSpriteEffects((Ov002SpriteEffects *)gOv002_SpriteEffects);
    Ov002_InitDuelStatus(&gOv002_DuelStatus);
    ((Ov002StatusPanel *)&gOv002_DuelStatus)->portraitIds[0] = gSharedState.duelists[0];
    ((Ov002StatusPanel *)&gOv002_DuelStatus)->portraitIds[1] = gSharedState.duelists[1];
    Ov002_LoadSmallCardBack(&gOv002_SmallCardCache, &gOv002_DuelStatus, gSharedState.duelists[1],
            gSharedState.duelists[0]);
    Ov002_InitDuelBanners(&gOv002_DuelBanner);
    Ov002_InitBoardView(&gOv002_BoardView.markers);
    Ov002_InitPhaseBar(&gOv002_PhaseBar);
    Ov002_InitCardInfoGraphics(gOv002_CardInfo);
    Ov002_InitActionMenu((Ov002ButtonPanel *)&gOv002_ActionMenu);
    Ov002_InitDialogGraphics(&gOv002_Dialog);
    Ov002_SetCardTextView(0);
    if (gSharedState.duelType == PUZZLE_DUEL) {
        script = File_Load((char *)Puzzle_GetFile(gSharedState.puzzle), 4, 0);
        Ov002_InitPuzzleDuel(script);
        Task_InvokeLocked(script);
    } else if (gSharedState.duelType == 2) {
        Ov002_InitKind1Duel();
    } else {
        Ov002_InitDuel();
    }
    G2x_SetPlaneBrightness(&REG_BLDCNT, PLANES_AND_BACKDROP, -16);
    G2x_SetPlaneBrightness(&REG_DB_BLDCNT, PLANES_AND_BACKDROP, -16);
    Ov002_LoadDuelField(&gOv002_BoardView.markers);
    Ov002_StartDuelBannerMode(&gOv002_DuelBanner, BANNER_ROUND, 0);
    gOv002_DuelScene.music = Ov002_ChooseDuelMusic();
    Sound_PlayMusic(gOv002_DuelScene.music, 1, 0, -1);
    gSharedState.vblanks = 0;
    return 1;
}
