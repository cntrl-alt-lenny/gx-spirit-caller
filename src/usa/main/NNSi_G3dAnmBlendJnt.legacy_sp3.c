#include <nitro/mi.h>
#include <nitro/vec.h>

#include "game/library_objects.h"

typedef long long s64;

/* An animation bound to a model; several chained ones are blended by their weights. */
struct G3dAnmObj {
    int unk00;
    int weight; /* 0x04: 0x1000 is one */
    int unk08;
    void (*func)(G3dJointResult *joint, G3dAnmObj *anmObj, int dataIndex); /* 0x0c */
    G3dAnmObj *next;                                                       /* 0x10 */
    unsigned char unk14[6];
    /* 0x1a, per joint: bits 0-7 the index in the animation data; bit 8 set and bit 9 clear if it
     * has one */
    unsigned short map[1];
};

extern void blendScaleVec_(int *a, int *b, int s, int flag);
extern int Fx_Divide(int numerator, int denominator);
extern void VEC_CrossProduct(int *left, int *right, int *out);

/* Gets the transform of a joint from a chain of animations; 0 if none of them moves it. */
int NNSi_G3dAnmBlendJnt(G3dJointResult *joint, G3dAnmObj *anmObj, int jointNo) {
    G3dJointResult temp;
    G3dAnmObj *other, *last;
    int total, count, scale;
    unsigned short entry;

    if (anmObj->next == 0) {
        entry = anmObj->map[jointNo];
        if ((entry & 0x300) != 0x100) {
            return 0;
        }
        anmObj->func(joint, anmObj, entry & 0xff);
        return 1;
    }
    total = 0;
    count = 0;
    other = anmObj;
    do {
        if ((other->map[jointNo] & 0x300) == 0x100) {
            total += other->weight;
            last = other;
            count++;
        }
        other = other->next;
    } while (other != 0);
    if (total == 0) {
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
            if (total == 0x1000) {
                scale = anmObj->weight;
            } else {
                scale = Fx_Divide(anmObj->weight, total);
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
    VEC_CrossProduct(&joint->rotation[0], &joint->rotation[3], &joint->rotation[6]);
    VEC_Normalize(&joint->rotation[0], &joint->rotation[0]);
    VEC_Normalize(&joint->rotation[6], &joint->rotation[6]);
    VEC_CrossProduct(&joint->rotation[6], &joint->rotation[0], &joint->rotation[3]);
    return 1;
}
