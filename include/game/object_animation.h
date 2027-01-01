#ifndef GAME_OBJECT_ANIMATION_H_
#define GAME_OBJECT_ANIMATION_H_

#include "game/object3d.h"

/* Create, configure and release animation tracks and their state. */

/* mode of the Object3d_Set...Mode functions. Only ANIMATION_SET_FRAME uses frame. */
enum {
    ANIMATION_REWIND,               /* to frame 0, and stop */
    ANIMATION_PLAY,
    ANIMATION_PLAY_BACKWARD,
    ANIMATION_STEP,                 /* one frame */
    ANIMATION_STEP_BACKWARD,
    ANIMATION_STOP,
    ANIMATION_SET_FRAME,            /* and stop */
    ANIMATION_NEW_FRAME             /* clears the done mark: Object3d_Update advances it again */
};

extern void *Object3d_AllocColourStates(int count);
extern void *Object3d_AllocMatrixStates(int count);
extern void *Object3d_AllocTextureStates(int count);
extern void *Object3d_AllocVisibilityStates(int count);
extern Object3d *Object3d_CreateAnimatedChild(Model *model, Object3d *parent,
    TextureTracks *textureTracks, int mode);
extern Object3d *Object3d_CreateWithAnimation(Model *model, TextureTracks *textureTracks, int mode);
extern int Object3d_FreeColourStates(void *block);
extern int Object3d_FreeColourTracks(ColourTracks *group);
extern int Object3d_FreeMatrixStates(void *block);
extern int Object3d_FreeMatrixTracks(MatrixTracks *group);
extern int Object3d_FreeNodeAnimation(void *block);
extern int Object3d_FreeTextureStates(void *block);
extern int Object3d_FreeTextureTracks(TextureTracks *list);
extern int Object3d_FreeVisibilityStates(void *block);
extern int Object3d_FreeVisibilityTracks(VisibilityTracks *list);
/* The five below: mode is ANIMATION_...; loop is 0 or 1; negative leaves it as it is, but the node
 * animation stores it in any case. */
extern int Object3d_SetColourAnimationMode(Object3d *object, unsigned int mode, int frame,
    int loop);
extern int Object3d_SetMatrixAnimationMode(Object3d *object, unsigned int mode,
    unsigned int frame, int loop);
extern int Object3d_SetNodeAnimationMode(Object3d *object, int mode, unsigned int frame,
    int loop);
extern int Object3d_SetTextureFrameMode(Object3d *object, unsigned int mode, int frame, int loop);
extern int Object3d_SetVisibilityFrameMode(Object3d *object, unsigned int mode, int frame,
    int loop);

#endif /* GAME_OBJECT_ANIMATION_H_ */
