#include "../game/model_commands.h"
#include "../game/model_callbacks.h"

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
