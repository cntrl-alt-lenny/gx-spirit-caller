/* Ov002_IsRemoteEffect: guard on D016C->f_d0c, then compare
 * gOv002_DuelInfo[1] against (self->bit14 ^ self->b0) of self->f_2. */
#include "ov002_core.h"

struct Ov002Self2 {
    unsigned short f0;
    unsigned short b0 : 1;
    unsigned short pad : 13;
    unsigned short bit14 : 1;
    unsigned short pad2 : 1;
};
extern int gOv002_DuelInfo[];

int Ov002_IsRemoteEffect(struct Ov002Self2 *self) {
    if (D016C->f_d0c == 0)
        return 0;
    return gOv002_DuelInfo[1] != (self->b0 ^ self->bit14);
}
