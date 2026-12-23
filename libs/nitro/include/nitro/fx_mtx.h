/* nitro/fx_mtx.h: fixed-point matrices (1.0 is 0x1000), as far as our code uses them.
 *
 * Worked out from this game's own code. Elements are stored row by row. */
#ifndef NITRO_FX_MTX_H_
#define NITRO_FX_MTX_H_

#include <nitro/types.h>

/* 0x10 bytes. Evidence: G2x_SetBGyAffine_ reads four words. */
struct Mtx22 {
    fx32 m[4];
};

/* 0x24 bytes. Evidence: MTX_Identity33_ writes nine words, MTX_ScaleApply33 scales the rows. */
typedef struct MtxFx33 {
    fx32 m[9];
} MtxFx33;

/* 0x30 bytes: a 3x3 matrix and a row with the translation. Evidence: MTX_Identity43_ writes twelve
 * words, MTX_ScaleApply43 scales the first nine and copies the last three. */
typedef struct MtxFx43 {
    fx32 m[12];
} MtxFx43;

#endif
