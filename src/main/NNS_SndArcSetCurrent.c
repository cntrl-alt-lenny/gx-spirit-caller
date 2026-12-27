extern int gSndArcCurrent;

int NNS_SndArcSetCurrent(int new_val) {
    int old = gSndArcCurrent;
    gSndArcCurrent = new_val;
    return old;
}
