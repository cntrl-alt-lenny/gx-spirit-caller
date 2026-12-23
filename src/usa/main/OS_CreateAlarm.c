/* OS_CreateAlarm: clear two fields at offsets 0 and 8. */

void OS_CreateAlarm(int *p) {
    p[0] = 0;
    p[2] = 0;
}
