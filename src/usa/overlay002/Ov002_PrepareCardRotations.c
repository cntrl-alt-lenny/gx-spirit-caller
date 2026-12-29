#include "../game/ov002_oam.h"
#include "../game/ov002_board.h"
#include "../game/angle_tables.h"

#include <nnsys/g2d.h>

extern void MTX_Rot22_(int *matrix, int a, int b);

void Ov002_PrepareCardRotations(void) {
    int matrix[4];

    MTX_Rot22_(matrix, gSinCosTable_QuarterTurn[0].sine, gSinCosTable_QuarterTurn[0].cosine);
    gOv002_CardRotationAffines[0] = NNS_G2dEntryOamManagerAffine(&gOv002_BoardOamManager, matrix);
    MTX_Rot22_(matrix, gSinCosTable_Deg270[0].sine, gSinCosTable_Deg270[0].cosine);
    gOv002_CardRotationAffines[1] = NNS_G2dEntryOamManagerAffine(&gOv002_BoardOamManager, matrix);
}
