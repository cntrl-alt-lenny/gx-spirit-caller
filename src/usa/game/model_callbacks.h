#ifndef GAME_MODEL_CALLBACKS_H_
#define GAME_MODEL_CALLBACKS_H_

#include "library_objects.h"

typedef struct G3dShape {
    unsigned short kind;
    char pad02[6];
    int displayListOffset;          /* From the shape. */
    int displayListSize;            /* Bytes. */
} G3dShape;

extern void G3d_SendDisplayList(G3dRenderState *state, int unused, G3dShape *shape,
    unsigned int unusedShapeIndex);

struct G3dMaterial;

typedef void (*JointScale)(G3dJointResult *, const void *, unsigned char *, int);
extern JointScale gG3dJointScaleFuncs[3];
extern void NNSi_G3dGetJointScaleBasic(G3dJointResult *obj, const void *data, unsigned char *arg,
    int mask);
typedef void (*MaterialHandler)(G3dRenderState *, int, struct G3dMaterial *, unsigned int);
extern MaterialHandler gG3dMaterialFuncs[4];
typedef void (*SbcCommandHandler)(G3dRenderState *, int);
extern SbcCommandHandler gG3dSbcCommandFuncs[32];
typedef void (*SendJointSrt)(G3dJointResult *);
extern SendJointSrt gG3dSendJointSrtFuncs[3];
typedef void (*SendTexMtx)(G3dMatResult *);
extern SendTexMtx gG3dSendTexMtxFuncs[4];
typedef void (*ShapeHandler)(G3dRenderState *, int, G3dShape *, unsigned int);
extern ShapeHandler gG3dShapeFuncs[4];
typedef void (*TextureTransform)(int *, G3dMatResult *);
extern TextureTransform gG3dTexMatrixFuncs[8];
extern TextureTransform gG3dTextureMatrix3Funcs[8];
extern TextureTransform gG3dTextureMatrixFuncs2[8];

#endif
