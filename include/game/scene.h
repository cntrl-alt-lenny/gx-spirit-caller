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

typedef struct {
    unsigned long long seed, multiplier, increment;     /* the step wraps at 64 bits */
} SceneRandom;
extern SceneRandom gRandom;
extern SceneStack gSave_SceneStack;       /* gSave.sceneStack */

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
extern void Duel_SetUpFixedOpponent(int value);     /* handles story duel type 4 */

#endif /* GAME_SCENE_H_ */
