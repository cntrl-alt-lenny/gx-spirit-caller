#ifndef GAME_OBJECT_MODEL_H_
#define GAME_OBJECT_MODEL_H_

#include "../game/object3d.h"

/* Prepare 3D models, their materials and display lists for drawing. */

extern int Object3d_AdjustPaletteBrightness(Object3d *object, int index, int amount);
extern int Object3d_ApplyMaterial(Object3d *object, int materialIndex);
extern int Object3d_CheckFileFits(const char *path);
extern int Object3d_CopyDisplayLists(DisplayList *dst, const void *src, void *fileBase,
    unsigned count);
extern int Object3d_CopyDrawIndices(unsigned char *dst, const unsigned int *src,
    unsigned int count);
extern int Object3d_CopyMaterials(void *dst, const void *src, int count);
extern int Object3d_CopyNodeIndices(void *dst, const void *src, int count);
extern int Object3d_CopyNodes(void *dst, const void *src, int count);
extern Object3d *Object3d_Create(Model *model);
extern int Object3d_DiscardPaletteBackup(Object3d *object);
extern void Object3d_Draw(void);
extern void Object3d_DrawNode(Object3d *object, int nodeIndex);
extern int Object3d_EncodeTextureHeight(int pixels);
extern int Object3d_EncodeTextureWidth(int pixels);
extern int Object3d_FreeResources(Object3d *object);
extern int Object3d_GetTextureFlipMask(int sMode, int tMode);
extern int Object3d_GetTextureRepeatMask(int sMode, int tMode);
extern void Object3d_Init(int count);
extern Object3dView *Object3d_InitView(int kind, int index);
extern void *Object3d_LoadFile(const char *path);
extern int Object3d_MovePendingPalette(void);
extern int Object3d_MovePendingTexture(void);
extern int Object3d_PrepareTextures(Object3d *object);
extern int Object3d_RequestPaletteMove(Object3d *object, int index, u32 address, int mode);
extern int Object3d_RequestTextureMove(Object3d *object, int index, u32 address, int mode);
extern int Object3d_SetAlphaScaleMask(Object3d *object, int bit, int enabled);
extern int Object3d_SetMaterialEnableMask(Object3d *object, int bit, int enabled);
extern int Object3d_SetMaterialLights(Object3d *object, int index, unsigned int flags);
extern int Object3d_SetNodeVisibilityMask(Object3d *object, int bit, int enabled);
extern void Object3d_SetPaletteBase(unsigned int x, int mode);
extern int Object3d_SetPaletteOverride(Object3d *object, int index, int address);
extern int Object3d_SetTextureOverride(Object3d *object, int index, int address,
    ModelTexture *texture);
extern void Object3d_SetTextureParameters(Object3d *object, ModelTexture *texture,
    ModelMaterial *material, int texgen, unsigned int address);
extern int Object3d_SetZeroAlphaMask(Object3d *object, int bit, int enabled);
extern void Object3d_Update(void);
extern int Object3d_UploadAdjustedPalette(void);

#endif /* GAME_OBJECT_MODEL_H_ */
