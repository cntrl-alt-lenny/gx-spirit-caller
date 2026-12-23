/* NNS_SndArcSetCurrent: atomic-style swap of data_021a5720; return previous value. */

extern int data_021a5720;

int NNS_SndArcSetCurrent(int new_val) {
    int old = data_021a5720;
    data_021a5720 = new_val;
    return old;
}
