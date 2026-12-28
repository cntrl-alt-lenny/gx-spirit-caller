extern char gSNDi_AlarmHandlers[];

void SNDi_IncAlarmId(int idx) {
    unsigned char *p = (unsigned char *)(gSNDi_AlarmHandlers + idx * 0xc + 0x8);
    *p = (unsigned char)(*p + 1);
}
