#include <nnsys/g2d.h>

extern short data_020bfe8c[];
extern short data_020c1e8c[];
extern char data_ov002_022d0eb8[];
extern int data_ov002_022d0f2c[];
/* The existing definition uses (void), but its body consumes r0, r1 and r2. */
extern void MTX_Rot22_();

void func_ov002_0229d148(void) {
    int matrix[4];
    MTX_Rot22_(matrix, data_020bfe8c[0], data_020bfe8c[1]);
    data_ov002_022d0f2c[0] = NNS_G2dEntryOamManagerAffine(data_ov002_022d0eb8, matrix);
    MTX_Rot22_(matrix, data_020c1e8c[0], data_020c1e8c[1]);
    data_ov002_022d0f2c[1] = NNS_G2dEntryOamManagerAffine(data_ov002_022d0eb8, matrix);
}
