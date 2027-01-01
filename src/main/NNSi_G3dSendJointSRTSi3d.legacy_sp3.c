#include "game/model_commands.h"
#include <nnsys/g3d_ge.h>

#include "game/library_objects.h"

typedef long long s64;

/* Sends the transform of a joint whose scale goes on to its children: takes the parent's scale off,
 * moves and turns, and puts it on again. Parts that change nothing are left out. */
void NNSi_G3dSendJointSRTSi3d(G3dJointResult *joint) {
    int translation[3];
    int sendsTranslation = 0;
    int parentScaleIsOne =
        joint->flags & (G3D_JOINT_SCALE_FACTOR_ONE | G3D_JOINT_INVERSE_PARENT_SCALE_ONE);

    if (parentScaleIsOne == 0) {
        NNS_G3dGeBufferOP_N(0x1b, joint->inverseParentScale, 3);
    }
    if (!(joint->flags & G3D_JOINT_TRANS_ZERO)) {
        if (parentScaleIsOne != 0) {
            sendsTranslation = 1;
        } else {
            translation[0] = (int)(((s64)joint->translation[0] * joint->scaleFactor[0]) >> 12);
            translation[1] = (int)(((s64)joint->translation[1] * joint->scaleFactor[1]) >> 12);
            translation[2] = (int)(((s64)joint->translation[2] * joint->scaleFactor[2]) >> 12);
            NNS_G3dGeBufferOP_N(0x1c, translation, 3);
        }
    }
    if (!(joint->flags & G3D_JOINT_ROT_ZERO)) {
        if (sendsTranslation) {
            /* Rotation and translation together. */
            NNS_G3dGeBufferOP_N(0x19, joint->rotation, 0xc);
        } else {
            NNS_G3dGeBufferOP_N(0x1a, joint->rotation, 9);
        }
    } else {
        if (sendsTranslation) {
            NNS_G3dGeBufferOP_N(0x1c, joint->translation, 3);
        }
    }
    if (parentScaleIsOne == 0) {
        NNS_G3dGeBufferOP_N(0x1b, joint->scaleFactor, 3);
    }
    if (!(joint->flags & G3D_JOINT_SCALE_ONE)) {
        NNS_G3dGeBufferOP_N(0x1b, joint->scale, 3);
    }
}
