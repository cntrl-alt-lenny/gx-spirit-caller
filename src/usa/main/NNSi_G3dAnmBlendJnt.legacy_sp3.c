#include <nitro/mi.h>
#include <nitro/vec.h>

#include "../game/library_objects.h"

typedef long long s64;

extern void blendScaleVec_(int *a, int *b, int s, int flag);
extern int Fx_Divide(int numerator, int denominator);
extern void VEC_CrossProduct(Vec3 *left, Vec3 *right, Vec3 *result);

/* A single object uses its mapping regardless of weight. Longer chains reject zero total weight
 * before using a sole match directly or blending several matches. */
int NNSi_G3dAnmBlendJnt(G3dJointResult *joint, G3dAnmObj *anmObj, int jointNo) {
    G3dJointResult temp;
    G3dAnmObj *other, *last;
    int totalWeight, count, scale;
    unsigned short entry;

    if (anmObj->next == 0) {
        entry = anmObj->map[jointNo];
        if ((entry & 0x300) != 0x100) {
            return 0;
        }
        anmObj->func(joint, anmObj, entry & 0xff);
        return 1;
    }
    totalWeight = 0;
    count = 0;
    other = anmObj;
    do {
        if ((other->map[jointNo] & 0x300) == 0x100) {
            totalWeight += other->weight;
            last = other;
            count++;
        }
        other = other->next;
    } while (other != 0);
    if (totalWeight == 0) {
        return 0;
    }
    if (count == 1) {
        last->func(joint, last, last->map[jointNo] & 0xff);
        return 1;
    }
    MIi_CpuClearFast(0, joint, sizeof(G3dJointResult));
    joint->flags = -1;
    do {
        entry = anmObj->map[jointNo];
        if ((entry & 0x300) == 0x100 && anmObj->weight > 0) {
            anmObj->func(&temp, anmObj, entry & 0xff);
            if (totalWeight == 0x1000) {
                scale = anmObj->weight;
            } else {
                scale = Fx_Divide(anmObj->weight, totalWeight);
            }
            blendScaleVec_(joint->scale, temp.scale, scale, temp.flags & G3D_JOINT_SCALE_ONE);
            blendScaleVec_(joint->unk10, temp.unk10, scale, temp.flags & G3D_JOINT_UNK10_ONE);
            blendScaleVec_(joint->unk1c, temp.unk1c, scale, temp.flags & G3D_JOINT_UNK1C_ONE);
            if (!(temp.flags & G3D_JOINT_TRANS_ZERO)) {
                joint->translation[0] += (int)(((s64)scale * temp.translation[0]) >> 12);
                joint->translation[1] += (int)(((s64)scale * temp.translation[1]) >> 12);
                joint->translation[2] += (int)(((s64)scale * temp.translation[2]) >> 12);
            }
            /* only two axes are added up; the third follows from them below */
            if (!(temp.flags & G3D_JOINT_ROT_ZERO)) {
                joint->rotation[0] += (scale * temp.rotation[0]) >> 12;
                joint->rotation[1] += (scale * temp.rotation[1]) >> 12;
                joint->rotation[2] += (scale * temp.rotation[2]) >> 12;
                joint->rotation[3] += (scale * temp.rotation[3]) >> 12;
                joint->rotation[4] += (scale * temp.rotation[4]) >> 12;
                joint->rotation[5] += (scale * temp.rotation[5]) >> 12;
            } else {
                joint->rotation[0] += scale;
                joint->rotation[4] += scale;
            }
            joint->flags &= temp.flags;
        }
        anmObj = anmObj->next;
    } while (anmObj != 0);
    VEC_CrossProduct(&joint->axes[0], &joint->axes[1], &joint->axes[2]);
    VEC_Normalize(&joint->axes[0], &joint->axes[0]);
    VEC_Normalize(&joint->axes[2], &joint->axes[2]);
    VEC_CrossProduct(&joint->axes[2], &joint->axes[0], &joint->axes[1]);
    return 1;
}
