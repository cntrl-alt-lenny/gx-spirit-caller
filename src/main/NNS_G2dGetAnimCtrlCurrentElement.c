/* NNS_G2dGetAnimCtrlCurrentElement: 2-deref read `**p`. */

void *NNS_G2dGetAnimCtrlCurrentElement(void *p) {
    return **(void ***)p;
}
