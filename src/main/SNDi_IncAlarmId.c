extern char data_021a8220[];

void SNDi_IncAlarmId(int idx) {
    unsigned char *p = (unsigned char *)(data_021a8220 + idx * 0xc + 0x8);
    *p = (unsigned char)(*p + 1);
}
