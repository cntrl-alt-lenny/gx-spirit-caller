extern int gSndLockedCaptureMask, gSndAlarmUseMask, gSndLockedChannels;

void NNSi_SndInitResourceMgr(void) {
    gSndLockedChannels = 0;
    gSndLockedCaptureMask = 0;
    gSndAlarmUseMask = 0;
}
