#ifndef GAME_SCRIPT_LAYERS_H_
#define GAME_SCRIPT_LAYERS_H_

#include "../game/script_shared.h"
#include "../game/script_objects.h"

/* Drive scripted sprites, backgrounds and palette changes. */

extern int LoadQueue_Reset(void);
extern int Script_ComputeDampedShake(int elapsed, int duration, int unused, int *target, int *out);
extern ScriptBackground *Script_CreateBackground(const void *value);
extern ScriptObjectState *Script_CreateSharedObject(const void *script);
extern ScriptSprite *Script_CreateSprite(const void *value);
extern int Script_DrawAll(ScriptPlayer *player);
extern int Script_DrawBackground(ScriptBackground *background);
extern int Script_FreeBackgroundPool(void);
extern int Script_FreeSpritePool(void);
extern u32 Script_GetFrame(void);
extern int Script_InitBackgroundPool(int count);
extern int Script_InitSpritePool(int count);
extern int Script_LoadAnimatedSprite(ScriptSprite *sprite, ScriptAnimationData *data, int source);
extern int Script_QueueBackgroundLoad(ScriptBackground *background);
extern int Script_QueueSpriteLoad(ScriptSprite *sprite);
extern int Script_ResetBackground(ScriptBackground *background, ScriptBackgroundData *data);
extern int Script_ResetSprite(ScriptSprite *sprite, ScriptSpriteData *data);
extern int Script_SendSpriteLists(void);
extern int Script_SetAnimationMask(ScriptSprite *sprite, int index, int on);
extern int Script_SetBackgroundPaletteTransition(ScriptBackground *background, int amount,
    int duration);
extern int Script_SetBackgroundPriority(ScriptBackground *o);
extern int Script_SetCellPlayback(ScriptSprite *sprite, int paused, int playbackFlags, int index,
    int startFrame);
extern int Script_SetSpritePaletteTransition(ScriptSprite *sprite, int amount, int duration);
extern int Script_StepBackgroundPalette(ScriptBackground *background);
extern int Script_TickCellAnimations(ScriptSprite *sprite);
extern int Script_UpdateAll(ScriptPlayer *player);
extern int Script_UpdateBackground(ScriptBackground *background);
extern int Script_UpdateBackgroundPlanes(ScriptBackground *background);
extern int Script_UpdateSprite(ScriptSprite *sprite);
extern int Script_UpdateWindowPlanes(ScriptEffect *effect);
extern int Script_UploadBackgroundPalette(ScriptBackground *background, void *colours, int offset,
    int size);
extern int Script_UploadSpritePalette(ScriptSprite *sprite, void *a, int b, int c);

#endif /* GAME_SCRIPT_LAYERS_H_ */
