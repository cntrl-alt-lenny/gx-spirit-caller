#ifndef GAME_SCRIPT_VIEWS_H_
#define GAME_SCRIPT_VIEWS_H_

#include "../game/script_objects.h"

/* Set up scripted cameras, lights, effects and model transforms. */

extern int ScriptObject_Calculate(ScriptObjectState *object, int operation, int index, int right);
extern int ScriptObject_Compare(ScriptObjectState *object, u32 flags, int index, int right);
extern int ScriptPlayer_GetOption(int option);
extern int ScriptPlayer_PauseUpdates(Script *slot);
extern int Script_AllocMotionSlot(int startFrame);
extern int Script_ApplyCamera(ScriptCamera *camera);
extern int Script_ApplyEffect(ScriptEffect *effect);
extern int Script_ApplyLights(ScriptLightSet *lights);
extern int Script_ApplyModelTransform(ScriptModel *model);
extern ScriptCamera *Script_CreateCamera(const void *value);
extern ScriptEffect *Script_CreateEffect(const void *value);
extern ScriptLightSet *Script_CreateLightSet(const void *value);
extern int Script_DrawModel(ScriptModel *model);
extern int Script_DrawModelVertices(ScriptModel *model);
extern int Script_FreeCameraMotions(ScriptCamera *o);
extern int Script_FreeCameraPool(void);
extern int Script_FreeEffectMotions(ScriptEffect *o);
extern int Script_FreeEffectPool(void);
extern int Script_FreeLightPool(void);
extern int Script_GetBillboardMatrix(Matrix43 *dst);
extern int Script_GetCameraVectors(ScriptCamera *src, ScriptVec *o1, ScriptVec *o2, ScriptVec *o3);
extern int Script_InitCameraPool(int count);
extern int Script_InitEffectPool(int count);
extern int Script_InitLightPool(int count);
extern int Script_IsModelReady(ScriptModel *model);
extern int Script_ResetCamera(ScriptCamera *camera);
extern int Script_ResetDisplayEffects(void);
extern int Script_ResetEffect(ScriptEffect *o);
extern int Script_ResetLights(ScriptLightSet *o);
extern int Script_SetBillboardMatrix(const Matrix43 *src);
extern int Script_UpdateLights(ScriptLightSet *o);
extern int Script_WriteMotionData(int slot, int *src, int count);

#endif /* GAME_SCRIPT_VIEWS_H_ */
