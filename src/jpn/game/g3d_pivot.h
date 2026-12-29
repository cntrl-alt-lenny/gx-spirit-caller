#ifndef GAME_G3D_PIVOT_H_
#define GAME_G3D_PIVOT_H_

/* Matrix cells for the four coefficients outside the pivot's row and column. */
typedef struct {
    unsigned char firstA, firstB, secondB, secondA;
} G3dPivotCells;

extern const G3dPivotCells gG3dPivotCells[9];

#endif
