#ifndef GAME_OBJECT_ANIMATION_H_
#define GAME_OBJECT_ANIMATION_H_

#include "../game/object3d.h"

/* Create, configure and release animation tracks and their state. */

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
extern int Object3d_SetColourAnimationMode(Object3d *o, unsigned int mode, int val, int flag);
extern int Object3d_SetMatrixAnimationMode(Object3d *object, unsigned int mode, unsigned int val,
    int flag);
extern int Object3d_SetNodeAnimationMode(Object3d *object, int mode, unsigned int val, int flag);
extern int Object3d_SetTextureFrameMode(Object3d *o, unsigned int mode, int val, int flag);
extern int Object3d_SetVisibilityFrameMode(Object3d *o, unsigned int mode, int val, int flag);

#endif /* GAME_OBJECT_ANIMATION_H_ */
