#include "../game/model_commands.h"
#include "../game/model_callbacks.h"

SbcCommandHandler gG3dSbcCommandFuncs[32] = {
    (SbcCommandHandler)NNSi_G3dFuncSbc_NOP,
    (SbcCommandHandler)NNSi_G3dFuncSbc_RET,
    (SbcCommandHandler)NNSi_G3dFuncSbc_NODE,
    (SbcCommandHandler)NNSi_G3dFuncSbc_MTX,
    (SbcCommandHandler)NNSi_G3dFuncSbc_MAT,
    (SbcCommandHandler)NNSi_G3dFuncSbc_SHP,
    (SbcCommandHandler)G3d_RunNodeTransformCommand,
    (SbcCommandHandler)NNSi_G3dFuncSbc_BB,
    (SbcCommandHandler)NNSi_G3dFuncSbc_BBY,
    (SbcCommandHandler)NNSi_G3dFuncSbc_NODEMIX,
    (SbcCommandHandler)NNSi_G3dFuncSbc_CALLDL,
    (SbcCommandHandler)NNSi_G3dFuncSbc_POSSCALE,
    (SbcCommandHandler)NNSi_G3dFuncSbc_ENVMAP,
    (SbcCommandHandler)NNSi_G3dFuncSbc_PRJMAP,
    /* The remaining 18 slots are zero. */
};
