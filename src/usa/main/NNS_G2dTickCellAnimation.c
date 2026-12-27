extern int NNS_G2dTickAnimCtrl(void *p, int step);
extern void ApplyCurrentAnimResult_(void *p);

void NNS_G2dTickCellAnimation(void *animation, int step) {
    int r = NNS_G2dTickAnimCtrl(animation, step);

    if (r == 0) {
        return;
    }
    ApplyCurrentAnimResult_(animation);
}
