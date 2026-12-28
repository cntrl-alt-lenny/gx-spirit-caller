/* jump_table (3 pointers, 0xc bytes) */
extern char NNSi_G3dGetJointScaleBasic;
extern char NNSi_G3dGetJointScaleMaya;
extern char NNSi_G3dGetJointScaleSi3d;

void *gG3dJointScaleFuncs[3] = {
    &NNSi_G3dGetJointScaleBasic,
    &NNSi_G3dGetJointScaleMaya,
    &NNSi_G3dGetJointScaleSi3d,
};
