/* NNS_SndArcSetCurrent: atomic-style swap of gSndArcCurrent; return previous value. */

extern int gSndArcCurrent;

int NNS_SndArcSetCurrent(int new_val) {
    int old = gSndArcCurrent;
    gSndArcCurrent = new_val;
    return old;
}
