void NNS_SndHandleReleaseSeq(int **pp) {
    int *p = *pp;
    if (p != 0) {
        *p = 0;
        *pp = 0;
    }
}
