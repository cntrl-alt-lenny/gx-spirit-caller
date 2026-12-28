#include "../game/model_callbacks.h"

/* gG3dTextureMatrixFuncs2 (32 bytes = 8 pointers). */

struct G3dMatResult;            /* game/library_objects.h */

extern void G3d_MakeTextureScaleRotateTranslate2(int *matrix, struct G3dMatResult *result);
extern void G3d_MakeTextureRotateTranslate2(int *matrix, struct G3dMatResult *result);
extern void G3d_MakeTextureScaleTranslate2(int *matrix, struct G3dMatResult *result);
extern void G3d_MakeTextureTranslate2(int *matrix, struct G3dMatResult *result);
extern void G3d_MakeTextureScaleRotate2(int *matrix, struct G3dMatResult *result);
extern void G3d_MakeTextureRotate2(int *matrix, struct G3dMatResult *result);
extern void G3d_MakeTextureScale2(int *matrix, struct G3dMatResult *result);
extern void G3d_MakeTextureIdentity2(int *p);

TextureTransform gG3dTextureMatrixFuncs2[8] = {
    (TextureTransform)G3d_MakeTextureScaleRotateTranslate2,
    (TextureTransform)G3d_MakeTextureRotateTranslate2,
    (TextureTransform)G3d_MakeTextureScaleTranslate2,
    (TextureTransform)G3d_MakeTextureTranslate2,
    (TextureTransform)G3d_MakeTextureScaleRotate2,
    (TextureTransform)G3d_MakeTextureRotate2,
    (TextureTransform)G3d_MakeTextureScale2,
    (TextureTransform)G3d_MakeTextureIdentity2,
};
