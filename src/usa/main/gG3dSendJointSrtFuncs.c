#include "../game/model_callbacks.h"

extern void NNSi_G3dSendJointSRTBasic(G3dJointResult *);
extern void NNSi_G3dSendJointSRTMaya(G3dJointResult *);
extern void NNSi_G3dSendJointSRTSi3d(G3dJointResult *);

SendJointSrt gG3dSendJointSrtFuncs[3] = {
    &NNSi_G3dSendJointSRTBasic,
    &NNSi_G3dSendJointSRTMaya,
    &NNSi_G3dSendJointSRTSi3d,
};
