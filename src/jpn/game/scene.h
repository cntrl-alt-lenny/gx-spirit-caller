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
extern int Scene_DrawConfirmHint(void);
extern void Scene_RecordCurrent(void);
extern int Scene_ReturnToPrevious(void);
extern void VBlank_HandleInterrupt(void);
extern void VBlank_SetSoundCallback(void (*callback)(void));
extern void VBlank_StartInterrupt(void);

#endif /* GAME_SCENE_H_ */
