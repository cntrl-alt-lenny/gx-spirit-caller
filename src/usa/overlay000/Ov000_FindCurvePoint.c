/* A point of a Hermite curve, which has two ends and a tangent at both. `time` goes from 0 to
 * FX(1). */
#include "../game/ov000_story.h"

#include "game/matrix44.h"

/* Rows give the coefficients of time cubed, time squared, time and the constant. */
const Matrix44 gOv000_HermiteMatrix = { {
     FX(2), -FX(2),  FX(1),  FX(1),
    -FX(3),  FX(3), -FX(2), -FX(1),
         0,      0,  FX(1),      0,
     FX(1),      0,      0,      0,
} };

extern void MTX_Concat44(Matrix44 *left, Matrix44 *right, Matrix44 *out);
extern void MTX_TransApply44(Matrix44 *src, Matrix44 *dst, int x, int y, int z);

void Ov000_FindCurvePoint(Vec3 *point, const Vec3 *start, const Vec3 *startTangent,
    const Vec3 *end, const Vec3 *endTangent, int time) {
    union {
        Matrix44 matrix;
        struct {
            Vec3 vector;
            int w;
        } rows[4];
    } curve;
    int time2, time3;

    curve.matrix.m[0] = start->x;
    curve.matrix.m[1] = start->y;
    curve.matrix.m[2] = start->z;
    curve.matrix.m[3] = 0;
    curve.matrix.m[4] = end->x;
    curve.matrix.m[5] = end->y;
    curve.matrix.m[6] = end->z;
    curve.matrix.m[7] = 0;
    curve.matrix.m[8] = startTangent->x;
    curve.matrix.m[9] = startTangent->y;
    curve.matrix.m[10] = startTangent->z;
    curve.matrix.m[11] = 0;
    curve.matrix.m[12] = endTangent->x;
    curve.matrix.m[13] = endTangent->y;
    curve.matrix.m[14] = endTangent->z;
    curve.matrix.m[15] = 0;
    /* MTX_Concat44 only reads its left input. */
    MTX_Concat44((Matrix44 *)&gOv000_HermiteMatrix, &curve.matrix, &curve.matrix);
    time2 = FX_MUL(time, time);
    time3 = FX_MUL(time2, time);
    MTX_TransApply44(&curve.matrix, &curve.matrix, time3, time2, time);
    *point = curve.rows[3].vector;
}
