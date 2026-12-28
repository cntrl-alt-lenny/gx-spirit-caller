#include "../game/model_callbacks.h"

extern void NNSi_G3dFuncSbc_NOP(struct G3dRenderState *state);
extern void NNSi_G3dFuncSbc_RET(struct G3dRenderState *state);
extern void NNSi_G3dFuncSbc_NODE(struct G3dRenderState *state);
extern void NNSi_G3dFuncSbc_MTX(struct G3dRenderState *state);
extern void NNSi_G3dFuncSbc_MAT(struct G3dRenderState *state, int options);
extern void NNSi_G3dFuncSbc_SHP(struct G3dRenderState *state, int options);
extern void G3d_RunNodeTransformCommand(struct G3dRenderState *state, int mode);
extern void NNSi_G3dFuncSbc_BB(struct G3dRenderState *state, int mode);
extern void NNSi_G3dFuncSbc_BBY(struct G3dRenderState *state, int mode);
extern void NNSi_G3dFuncSbc_NODEMIX(struct G3dRenderState *state);
extern void NNSi_G3dFuncSbc_CALLDL(struct G3dRenderState *state);
extern void NNSi_G3dFuncSbc_POSSCALE(struct G3dRenderState *state, int flag);
extern void NNSi_G3dFuncSbc_ENVMAP(struct G3dRenderState *state);
extern void NNSi_G3dFuncSbc_PRJMAP(struct G3dRenderState *state);

Handler_02084dc0 gG3dSbcCommandFuncs[32] = {
    (Handler_02084dc0)NNSi_G3dFuncSbc_NOP,
    (Handler_02084dc0)NNSi_G3dFuncSbc_RET,
    (Handler_02084dc0)NNSi_G3dFuncSbc_NODE,
    (Handler_02084dc0)NNSi_G3dFuncSbc_MTX,
    (Handler_02084dc0)NNSi_G3dFuncSbc_MAT,
    (Handler_02084dc0)NNSi_G3dFuncSbc_SHP,
    (Handler_02084dc0)G3d_RunNodeTransformCommand,
    (Handler_02084dc0)NNSi_G3dFuncSbc_BB,
    (Handler_02084dc0)NNSi_G3dFuncSbc_BBY,
    (Handler_02084dc0)NNSi_G3dFuncSbc_NODEMIX,
    (Handler_02084dc0)NNSi_G3dFuncSbc_CALLDL,
    (Handler_02084dc0)NNSi_G3dFuncSbc_POSSCALE,
    (Handler_02084dc0)NNSi_G3dFuncSbc_ENVMAP,
    (Handler_02084dc0)NNSi_G3dFuncSbc_PRJMAP,
    /* The remaining 18 slots are zero. */
};
