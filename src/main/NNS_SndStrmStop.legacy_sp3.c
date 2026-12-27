extern void ForceStopStrm(void *stream);

void NNS_SndStrmStop(int *o) {
    if ((o[9] << 31) >> 31) {
        ForceStopStrm(o);
    }
}
