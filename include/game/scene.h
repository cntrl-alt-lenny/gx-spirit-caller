#ifndef GAME_SCENE_H_
#define GAME_SCENE_H_

#include "scene2d.h"

/* A scene returns non-zero when it finishes. Scene_StartNext increments the mode
 * before looking up the next callback. That is why a return often subtracts one. */
typedef struct {
    SceneStep callback;
} SceneDispatch;
extern SceneDispatch gSceneCallback;

/* Scene_RequestByMode requests overlays if needed and returns the callback. */
typedef struct {
    SceneStep callback;
    int overlay, secondOverlay;     /* overlay -1: nothing to load */
    const char *label;              /* the name of the scene, in Shift_JIS */
} SceneEntry;

extern SceneEntry gSceneTable[];

/* A mode selects a scene index, -1 for none, or a callback with a nonzero top byte. */
typedef union {
    int index;
    SceneStep callback;
} SceneModeTarget;

extern volatile SceneModeTarget gSceneModeTargets[58];

/* SharedState.mode, the rows of gSceneModeTargets that have a scene. Scene_StartNext adds one first,
 * so a function that chooses a scene stores its mode minus one. */
enum {
    SCENE_MODE_LOGO = 1, SCENE_MODE_TITLE = 2, SCENE_MODE_MAP = 4, SCENE_MODE_ROOM = 6,
    SCENE_MODE_ACADEMY = 8, SCENE_MODE_DECK_EDIT = 10, SCENE_MODE_DECK_TUNE = 12,
    SCENE_MODE_TRADE_LIST = 14, SCENE_MODE_RECIPE_VIEW = 16, SCENE_MODE_LIMIT_LIST = 18,
    SCENE_MODE_CARD_LIST = 20, SCENE_MODE_WIRELESS = 22, SCENE_MODE_PACK_SHOP = 24,
    SCENE_MODE_TUTORIAL = 26, SCENE_MODE_PUZZLE = 28, SCENE_MODE_MAIL = 30,
    SCENE_MODE_PASSWORD = 32, SCENE_MODE_CREDITS = 34, SCENE_MODE_GAME_OVER = 36,
    SCENE_MODE_SAVE_ON_CLEAR = 38, SCENE_MODE_EFFECT_VIEWER = 40, SCENE_MODE_CHARA_MAKE = 42,
    SCENE_MODE_QUIZ = 44, SCENE_MODE_FRIEND_MENU = 46, SCENE_MODE_CLOSET = 48,
    SCENE_MODE_DUELIST_LIST = 50, SCENE_MODE_DUEL = 52, SCENE_MODE_WIFI = 54,
    SCENE_MODE_WIFI_SETTINGS = 56
};

/* SysWork_SetNextScene: the scene that the story asks for. */
enum {
    NEXT_SCENE_NONE, NEXT_SCENE_DUEL, NEXT_SCENE_RESET, NEXT_SCENE_TRADE_LIST, NEXT_SCENE_ROOM,
    NEXT_SCENE_CHARA_MAKE, NEXT_SCENE_MAP, NEXT_SCENE_GAME_OVER, NEXT_SCENE_CREDITS,
    NEXT_SCENE_QUIZ, NEXT_SCENE_DECK_TUNE
};

#include "scene_random.h"

extern int Scene_Run(void);
extern SceneStep Scene_RequestByMode(int mode);
extern int Scene_GetMode(void);
extern void Scene_SetFunction(SceneStep scene);
extern void Scene_StartNext(void);
extern void Scene_Push(void);
extern int Scene_Pop(void);
extern void Scene_Reset(void);
extern int Scene_ResumeSaved(void);
extern void Scene_StartNewGame(void);
extern void Scene_LeaveTitle(void);
extern int Scene_LeaveMapOrRoom(void);
extern int Scene_LeaveAcademy(void);
extern int Scene_FollowStoryFromAcademy(void);
extern int Scene_FollowStoryFromMapOrRoom(void);
extern StoryRequest *SysWork_GetStoryEvent(void);
extern int SysWork_GetNextScene(void);
extern void SysWork_SetNextScene(int scene);
extern void Duel_SetUpStory(int duelist, int duelType, int value);
extern void Duel_SetUpFixedOpponent(int unused);     /* handles story duel type 4 */

extern void Main_Init(void);
extern void Main_RunLoop(void);
extern void Main_SetTransferPoll(int value);
extern int Ov004_RunWifiScene(void);
extern int Ov004_RunWirelessScene(void);
extern int Ov006_RunReceiveRecipeScene(void);
extern int Ov006_RunSendRecipeScene(void);
extern int Ov006_RunSideExchangeScene(void);
extern int Ov006_RunTradeListScene(void);
extern int Ov006_RunWifiDeckEditScene(void);
extern int Ov009_RunPasswordScene(void);
extern int Ov010_RunPuzzleScene(void);
extern int Ov021_RunCreditsScene(void);
extern int Ov023_RunNameEntryScene(void);
extern void Overlay_Request(int first, int second, SceneStep start);
extern void Overlay_RunRequest(void);
/* In the scenes with this hint START confirms and these buttons leave. */
#define CONFIRM_LEAVE_KEYS \
    (KEY_A | KEY_B | KEY_SELECT | KEY_R | KEY_L | KEY_X | KEY_Y | 0x2000)
extern int Scene_DrawConfirmHint(void);
extern void Scene_RecordCurrent(void);
extern int Scene_ReturnToPrevious(void);
extern void VBlank_HandleInterrupt(void);
extern void VBlank_SetSoundCallback(void (*callback)(void));
extern void VBlank_StartInterrupt(void);

#endif /* GAME_SCENE_H_ */
