struct Obj {
    int f0;
    int pad4;
    int f8;
    int fc;
    int f10;
};
extern int SND_IsFinishedCommandTag(unsigned int a);
extern int SND_GetChannelStatus(void);

int NNS_SndWaveOutIsPlaying(struct Obj *o) {
    if (o->f8 == 0) {
        return 0;
    }
    if (o->fc == 0) {
        if (SND_IsFinishedCommandTag(o->f10) == 0) {
            return 1;
        }
        o->fc = 1;
    }
    if ((1 << o->f0) & SND_GetChannelStatus()) {
        return 1;
    }
    o->f8 = 0;
    return 0;
}
