#include "game/model_commands.h"
#include <nnsys/g3d_ge.h>

#include "game/library_objects.h"

typedef unsigned int u32;

/* Sends the transform of a joint: translation, the inverse of the parent's scale if the joint asks
 * for it (0x20), rotation and scale. Parts that change nothing are left out. */
void NNSi_G3dSendJointSRTMaya(G3dJointResult *joint) {
    int sendsTranslation;
    char *bytes = (char *)joint;
    u32 flags;

    flags = joint->flags;
    sendsTranslation = 0;
    if (!(flags & G3D_JOINT_TRANS_ZERO)) {
        sendsTranslation = 1;
    }
    if ((flags & 0x20) && !(flags & G3D_JOINT_SCALE_FACTOR_ONE)) {
        if (sendsTranslation != 0) {
            NNS_G3dGeBufferOP_N(0x1c, bytes + 0x4c, 3);
            sendsTranslation = 0;
        }
        NNS_G3dGeBufferOP_N(0x1b, bytes + 0x10, 3);
    }
    if (!(joint->flags & G3D_JOINT_ROT_ZERO)) {
        if (sendsTranslation != 0) {
            /* Rotation and translation together. */
            NNS_G3dGeBufferOP_N(0x19, bytes + 0x28, 0xc);
        } else {
            NNS_G3dGeBufferOP_N(0x1a, bytes + 0x28, 9);
        }
    } else if (sendsTranslation != 0) {
        NNS_G3dGeBufferOP_N(0x1c, bytes + 0x4c, 3);
    }
    if (!(joint->flags & G3D_JOINT_SCALE_ONE)) {
        NNS_G3dGeBufferOP_N(0x1b, bytes + 4, 3);
    }
}
