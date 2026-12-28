extern unsigned int gSndAlarmUseMask;

void NNS_SndFreeAlarm(int bit) {
    gSndAlarmUseMask &= ~(1u << bit);
}
