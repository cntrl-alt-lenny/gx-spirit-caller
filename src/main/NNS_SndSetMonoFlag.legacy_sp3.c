extern void SND_SetMasterPan(int pan);
extern void SND_ResetMasterPan(void);

void NNS_SndSetMonoFlag(int n) {
    if (n != 0) {
        SND_SetMasterPan(0x40);
    } else {
        SND_ResetMasterPan();
    }
}
