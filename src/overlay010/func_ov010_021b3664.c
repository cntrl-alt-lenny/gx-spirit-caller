/* func_ov010_021b3664: build a sprite-cell record arg0 — bind cell 0207e3bc to
 * it (0207fd60), free its handle (0207fce0), and seed the geometry fields. */
#include "ov010_core.h"
extern int NNS_G2dGetAnimSequenceByIdx(int a, int b);
extern void NNS_G2dInitCellAnimation(void *a, int b, int c);
extern void NNS_G2dSetCellAnimationSpeed(void *a, int b);
void func_ov010_021b3664(void *arg0, int arg1, int arg2) {
    char *p = arg0;
    NNS_G2dInitCellAnimation(arg0, NNS_G2dGetAnimSequenceByIdx(arg1, 0), arg2);
    NNS_G2dSetCellAnimationSpeed(arg0, 4096);
    *(int *)(p + 8) = 1;
    *(int *)(p + 92) = 0;
    *(short *)(p + 108) = 16;
    *(int *)(p + 104) = 1;
    *(short *)(p + 84) = 0;
    *(short *)(p + 86) = 0;
    *(short *)(p + 88) = 256;
    *(short *)(p + 90) = 192;
    *(int *)(p + 96) = 0;
    *(int *)(p + 100) = 192 / *(short *)(p + 108) - 1;
}
