extern void Snd_WriteTrackPitch(int player, unsigned int trackMask, int pitch);

void NNS_SndPlayerSetTrackPitch(void **handle, unsigned int trackMask, int pitch) {
    unsigned char *p = *handle;

    if (p == 0) {
        return;
    }
    Snd_WriteTrackPitch(p[60], trackMask, pitch);
}
