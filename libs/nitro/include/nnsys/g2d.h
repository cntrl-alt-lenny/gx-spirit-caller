/* nnsys/g2d.h: NitroSystem: cells and sprites.
 *
 * From our own matched code. Plain C types, because our files define u32 in two ways. `void *` is an
 * object whose type our files do not share yet. */
#ifndef NNSYS_G2D_H_
#define NNSYS_G2D_H_

#ifdef __cplusplus
extern "C" {
#endif

/* NULL when there is no such cell. */
void *NNS_G2dGetCellDataByIdx(void *cellBank, unsigned int index);
void NNS_G2dTickCellAnimation(void *animation, int step);
/* Returns 1 when all entries had room, else 0 and stores none. */
int NNS_G2dEntryOamManagerOam(void *manager, const void *entries, int count);
/* Returns the number of the matrix, or 0xfffe when there is no room. */
int NNS_G2dEntryOamManagerAffine(void *manager, const void *matrix);
/* How many sprites are free. */
unsigned short NNS_G2dGetOamManagerOamCapacity(void *manager);
void NNS_G2dSetCellAnimationSpeed(void *animation, int speed);
void NNS_G2dInitCellAnimation(void *animation, const void *sequence, const void *cellBank);
/* NULL when there is no such sequence. */
void *NNS_G2dGetAnimSequenceByIdx(void *animationBank, unsigned int index);
/* Empties the lists of sprites of both engines. */
void NNS_G2dInitOamManagerModule(void);
/* Reset starts a new frame, Apply sends the last one. */
void NNS_G2dResetOamManagerBuffer(void *manager);
void NNS_G2dApplyOamManagerToHW(void *manager);

#ifdef __cplusplus
}
#endif

#endif
