/* CellAnimation_CreateAll: counted loop. count = *(u16*)p (re-read each iteration). For
 * each i: arr[i] = CellAnimation_Alloc(1) [the 1 is loop-invariant, held in a callee
 * reg], then NNS_G2dInitCellAnimation(arr[i], NNS_G2dGetAnimSequenceByIdx(p, (u16)i), a1) with arr[i]
 * reloaded. NNS_G2dInitCellAnimation result is discarded. */

#include <nnsys/g2d.h>

typedef struct {
    unsigned short f_0;   /* +0x00 element count */
} list_f090;

extern int CellAnimation_Alloc(int a0);

void CellAnimation_CreateAll(list_f090 *p, int a1, int *arr) {
    int i;
    for (i = 0; i < p->f_0; i++) {
        arr[i] = CellAnimation_Alloc(1);
        NNS_G2dInitCellAnimation(arr[i], NNS_G2dGetAnimSequenceByIdx(p, (unsigned short)i), a1);
    }
}
