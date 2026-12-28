#include <nnsys/g3d_ge.h>

#include "../game/library_objects.h"

/* Sends the transform of a joint to the geometry engine, leaving out what changes nothing. */
void NNSi_G3dSendJointSRTBasic(const G3dJointResult *joint) {
    int flags = joint->flags;

    if (!(flags & G3D_JOINT_TRANS_ZERO)) {
        if (!(flags & G3D_JOINT_ROT_ZERO)) {
            /* MTX_MULT_4x3: the rotation and the translation behind it */
            NNS_G3dGeBufferOP_N(0x19, joint->rotation, 12);
        } else {
            NNS_G3dGeBufferOP_N(0x1c, joint->translation, 3); /* MTX_TRANS */
        }
    } else if (!(flags & G3D_JOINT_ROT_ZERO)) {
        NNS_G3dGeBufferOP_N(0x1a, joint->rotation, 9); /* MTX_MULT_3x3 */
    }

    if (!(joint->flags & G3D_JOINT_SCALE_ONE)) {
        NNS_G3dGeBufferOP_N(0x1b, joint->scale, 3); /* MTX_SCALE */
    }
}
