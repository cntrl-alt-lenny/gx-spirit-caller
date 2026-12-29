#ifndef GAME_MODEL_COMMANDS_H_
#define GAME_MODEL_COMMANDS_H_

#include "../game/library_objects.h"

/* Interpret model commands and apply joint transforms. */

extern void G3dDrawInternal_(G3dRenderState *state, G3dRenderObj *obj);
extern void G3dDrawInternal_Loop_(G3dRenderState *state);
extern void G3d_RunNodeTransformCommand(G3dRenderState *state, int mode);
extern void NNSi_G3dFuncSbc_BB(G3dRenderState *ctx, int mode);
extern void NNSi_G3dFuncSbc_BBY(G3dRenderState *render, int mode);
extern void NNSi_G3dFuncSbc_CALLDL(G3dRenderState *c);
extern void NNSi_G3dFuncSbc_ENVMAP(G3dRenderState *state);
extern void NNSi_G3dFuncSbc_MAT(G3dRenderState *state, int options);
extern void NNSi_G3dFuncSbc_MTX(G3dRenderState *o);
extern void NNSi_G3dFuncSbc_NODE(G3dRenderState *state);
extern void NNSi_G3dFuncSbc_NODEMIX(G3dRenderState *ctx);
extern void NNSi_G3dFuncSbc_NOP(G3dRenderState *state);
extern void NNSi_G3dFuncSbc_POSSCALE(G3dRenderState *state, int flag);
extern void NNSi_G3dFuncSbc_PRJMAP(G3dRenderState *state);
extern void NNSi_G3dFuncSbc_RET(G3dRenderState *state);
extern void NNSi_G3dFuncSbc_SHP(G3dRenderState *state, int options);
extern void NNSi_G3dSendJointSRTMaya(G3dJointResult *p);
extern void NNSi_G3dSendJointSRTSi3d(G3dJointResult *p);
extern void NNSi_G3dSendTexSRTSi3d(G3dMatResult *s);
extern void blendScaleVec_(int *a, int *b, int s, int flag);
extern void calcSrtCameraMtx_(void);

#endif /* GAME_MODEL_COMMANDS_H_ */
