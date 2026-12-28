#include <nnsys/g2d.h>

extern short gSinCosTable_QuarterTurn[];
extern short gSinCosTable_Deg270[];
extern char gOv002_BoardOamManager[];
extern int gOv002_CardRotationAffines[];
extern void MTX_Rot22_(int *matrix, int a, int b);

void Ov002_PrepareCardRotations(void) {
    int matrix[4];

    MTX_Rot22_(matrix, gSinCosTable_QuarterTurn[0], gSinCosTable_QuarterTurn[1]);
    gOv002_CardRotationAffines[0] = NNS_G2dEntryOamManagerAffine(gOv002_BoardOamManager, matrix);
    MTX_Rot22_(matrix, gSinCosTable_Deg270[0], gSinCosTable_Deg270[1]);
    gOv002_CardRotationAffines[1] = NNS_G2dEntryOamManagerAffine(gOv002_BoardOamManager, matrix);
}
