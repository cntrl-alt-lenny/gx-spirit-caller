extern unsigned int gSndAlarmUseMask;

int NNS_SndAllocAlarm(void) {
    int i;
    unsigned int bit = 1;

    for (i = 0; i < 8; i++) {
        if (!(gSndAlarmUseMask & bit)) {
            gSndAlarmUseMask |= bit;
            return i;
        }
        bit <<= 1;
    }
    return -1;
}
