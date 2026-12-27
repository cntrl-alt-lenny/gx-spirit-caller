extern char gOsThreadInfo[];

void CPS_SocDatagramMode(void) {
    char *q = *(char **)(gOsThreadInfo + 4);
    q = *(char **)(q + 0xa4);
    if (q) {
        *(char *)(q + 8) = 10;
        *(int *)(q + 0x44) = 0;
    }
}
