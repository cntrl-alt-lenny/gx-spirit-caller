#include "../game/matrix_ops.h"

#pragma thumb on

/* Fills a 2x2 rotation matrix, row by row. */
void MTX_Rot22_(int *matrix, int sinAngle, int cosAngle) {
    matrix[0] = cosAngle;
    matrix[1] = sinAngle;
    matrix[2] = -sinAngle;
    matrix[3] = cosAngle;
}

#pragma thumb reset
