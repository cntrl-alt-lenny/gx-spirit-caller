#include "../game/model_callbacks.h"

extern void NNSi_G3dGetJointScaleMaya(G3dJointResult *joint, const void *data, unsigned char *p,
        int flags);
extern void NNSi_G3dGetJointScaleSi3d(G3dJointResult *joint, const void *data,
        unsigned char *command, int flags);

/* Jump table of three joint scale functions. */
JointScale gG3dJointScaleFuncs[3] = {
    &NNSi_G3dGetJointScaleBasic,
    &NNSi_G3dGetJointScaleMaya,
    &NNSi_G3dGetJointScaleSi3d,
};
