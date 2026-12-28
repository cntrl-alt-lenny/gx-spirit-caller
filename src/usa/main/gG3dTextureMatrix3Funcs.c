#include "../game/model_callbacks.h"

/* gG3dTextureMatrix3Funcs (32 bytes = 8 pointers). */

struct G3dMatResult;            /* game/library_objects.h */

extern void G3d_MakeTextureScaleRotateTranslate3(int *matrix, struct G3dMatResult *result);
extern void G3d_MakeTextureRotateTranslate3(int *matrix, struct G3dMatResult *result);
extern void G3d_MakeTextureScaleTranslate3(int *matrix, struct G3dMatResult *result);
extern void G3d_MakeTextureTranslate3(int *matrix, struct G3dMatResult *result);
extern void G3d_MakeTextureScaleRotate3(int *matrix, struct G3dMatResult *result);
extern void G3d_MakeTextureRotate3(int *matrix, struct G3dMatResult *result);
extern void G3d_MakeTextureScale3(int *matrix, struct G3dMatResult *result);
extern void G3d_MakeTextureIdentity3(int *p);

TextureTransform gG3dTextureMatrix3Funcs[8] = {
    (TextureTransform)G3d_MakeTextureScaleRotateTranslate3,
    (TextureTransform)G3d_MakeTextureRotateTranslate3,
    (TextureTransform)G3d_MakeTextureScaleTranslate3,
    (TextureTransform)G3d_MakeTextureTranslate3,
    (TextureTransform)G3d_MakeTextureScaleRotate3,
    (TextureTransform)G3d_MakeTextureRotate3,
    (TextureTransform)G3d_MakeTextureScale3,
    (TextureTransform)G3d_MakeTextureIdentity3,
};
