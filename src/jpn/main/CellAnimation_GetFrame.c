/* CellAnimation_GetFrame: minimal pass-through thunk to NNS_G2dGetAnimCtrlCurrentFrame. */

extern unsigned int NNS_G2dGetAnimCtrlCurrentFrame(void *p);

unsigned int CellAnimation_GetFrame(void *p) {
    return NNS_G2dGetAnimCtrlCurrentFrame(p);
}
