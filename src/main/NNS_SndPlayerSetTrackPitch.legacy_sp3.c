extern void func_02095180(int player, unsigned int trackMask, int pitch);

void NNS_SndPlayerSetTrackPitch(void **handle, unsigned int trackMask, int pitch) {
    unsigned char *p = *handle;

    if (p == 0) {
        return;
    }
    func_02095180(p[60], trackMask, pitch);
}
