#ifndef GAME_TEXTURE_MATRICES_H_
#define GAME_TEXTURE_MATRICES_H_

#include "../game/library_objects.h"

#include "game/matrix44.h"

extern Matrix44 gEffectE1015TextureMatrix1;
extern Matrix44 gEffectE1015TextureMatrix2;

void G3d_LoadTextureMatrix(Matrix44 *matrix);

extern void G3d_MakeTextureIdentity2(int *p);
extern void G3d_MakeTextureIdentity3(int *p);
extern void G3d_MakeTextureRotate2(int *matrix, G3dMatResult *result);
extern void G3d_MakeTextureRotate3(int *matrix, G3dMatResult *result);
extern void G3d_MakeTextureRotateTranslate2(int *matrix, G3dMatResult *result);
extern void G3d_MakeTextureRotateTranslate3(int *matrix, G3dMatResult *result);
extern void G3d_MakeTextureScale2(int *matrix, G3dMatResult *result);
extern void G3d_MakeTextureScale3(int *matrix, G3dMatResult *result);
extern void G3d_MakeTextureScaleRotate2(int *matrix, G3dMatResult *result);
extern void G3d_MakeTextureScaleRotate3(int *matrix, G3dMatResult *result);
extern void G3d_MakeTextureScaleRotateTranslate2(int *matrix, G3dMatResult *result);
extern void G3d_MakeTextureScaleRotateTranslate3(int *matrix, G3dMatResult *result);
extern void G3d_MakeTextureScaleTranslate2(int *matrix, G3dMatResult *result);
extern void G3d_MakeTextureScaleTranslate3(int *matrix, G3dMatResult *result);
extern void G3d_MakeTextureTranslate2(int *matrix, G3dMatResult *result);
extern void G3d_MakeTextureTranslate3(int *matrix, G3dMatResult *result);
extern void G3d_SendTextureMatrix0(G3dMatResult *result);
extern void G3d_SendTextureMatrix2(G3dMatResult *result);
extern void G3d_SendTextureMatrix3(G3dMatResult *result);
extern void texmtxCalc_flagRS_(int texMtx[4][4], const G3dMatResult *material);
extern void texmtxCalc_flagR_(int texMtx[4][4], const G3dMatResult *material);
extern void texmtxCalc_flagS_(int texMtx[4][4], const G3dMatResult *material);
extern void texmtxCalc_flagTR_(int texMtx[4][4], const G3dMatResult *material);
extern void texmtxCalc_flagTS_(int texMtx[4][4], const G3dMatResult *material);
extern void texmtxCalc_flagT_(int texMtx[4][4], const G3dMatResult *material);
extern void texmtxCalc_flag_(int texMtx[4][4], const G3dMatResult *material);

#endif
