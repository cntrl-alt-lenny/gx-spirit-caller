/* jump_table (3 pointers, 0xc bytes) */
extern char NNSi_G3dSendJointSRTBasic;
extern char NNSi_G3dSendJointSRTMaya;
extern char NNSi_G3dSendJointSRTSi3d;

void *gG3dSendJointSrtFuncs[3] = {
    &NNSi_G3dSendJointSRTBasic,
    &NNSi_G3dSendJointSRTMaya,
    &NNSi_G3dSendJointSRTSi3d,
};
