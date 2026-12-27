#include <nnsys/g2d.h>

extern short data_020bff80[];
extern short data_020c1f80[];
extern char data_ov002_022d0f98[];
extern int data_ov002_022d100c[];
extern void MTX_Rot22_(void *matrix, int a, int b);

void Ov002_PrepareCardRotations(void) {
    int matrix[4];

    MTX_Rot22_(matrix, data_020bff80[0], data_020bff80[1]);
    data_ov002_022d100c[0] = NNS_G2dEntryOamManagerAffine(data_ov002_022d0f98, matrix);
    MTX_Rot22_(matrix, data_020c1f80[0], data_020c1f80[1]);
    data_ov002_022d100c[1] = NNS_G2dEntryOamManagerAffine(data_ov002_022d0f98, matrix);
}
