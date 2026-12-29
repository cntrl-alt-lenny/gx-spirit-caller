#ifndef GAME_MODEL_MATRICES_H_
#define GAME_MODEL_MATRICES_H_

#include <nitro/vec.h>

extern Vec3 gG3dGlobal_BasePosition;
extern struct MtxFx33 gG3dGlobal_ModelRotation;
extern struct MtxFx43 gNNS_G3dGlb_CameraMtx;
extern struct MtxFx43 gG3dGlobal_SrtCameraMtx;

extern struct MtxFx43 gNNS_G3dGlb_InvSrtCameraMtx;
extern Vec3 gG3dGlobal_BaseScale;
extern struct MtxFx43 gG3dGlb_InvViewMtx;

#endif
