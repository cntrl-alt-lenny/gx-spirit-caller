/* OS_IsAlarmAvailable: read u16 at data_021a65f0+0x0. */

extern char data_021a65f0[];

unsigned int OS_IsAlarmAvailable(void) {
    return *(unsigned short *)data_021a65f0;
}
