/* nnsys/g2d.h: NitroSystem: cells and sprites.
 *
 * From our own matched code. Plain C types, because our files define u32 in two ways. `void *` is an
 * object whose type our files do not share yet. */
#ifndef NNSYS_G2D_H_
#define NNSYS_G2D_H_

#ifdef __cplusplus
extern "C" {
#endif

struct CellAnimation;
struct AnimationBank;

struct G2dCellBank;
/* NULL when there is no such cell. */
void *NNS_G2dGetCellDataByIdx(struct G2dCellBank *cellBank, unsigned int index);
void NNS_G2dTickCellAnimation(struct CellAnimation *animation, int step);
/* Returns 1 when all entries had room, else 0 and stores none. */
int NNS_G2dEntryOamManagerOam(void *manager, const void *entries, int count);
/* Returns the number of the matrix, or 0xfffe when there is no room. */
int NNS_G2dEntryOamManagerAffine(void *manager, const void *matrix);
struct OamManager;
/* How many sprites are free. */
unsigned short NNS_G2dGetOamManagerOamCapacity(struct OamManager *manager);
void NNS_G2dSetCellAnimationSpeed(struct CellAnimation *animation, int speed);
void NNS_G2dInitCellAnimation(struct CellAnimation *animation, const void *sequence,
                              struct G2dCellBank *cellBank);
/* NULL when there is no such sequence. */
void *NNS_G2dGetAnimSequenceByIdx(struct AnimationBank *animationBank, unsigned int index);
/* Empties the lists of sprites of both engines. */
void NNS_G2dInitOamManagerModule(void);
/* Reset starts a new frame, Apply sends the last one. */
void NNS_G2dResetOamManagerBuffer(void *manager);
void NNS_G2dApplyOamManagerToHW(void *manager);

#ifdef __cplusplus
}
#endif

#endif
