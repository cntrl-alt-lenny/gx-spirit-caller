/* OS_IsAlarmAvailable: read u16 at gOsAlarmAvailable+0x0. */

extern char gOsAlarmAvailable[];

unsigned int OS_IsAlarmAvailable(void) {
    return *(unsigned short *)gOsAlarmAvailable;
}
