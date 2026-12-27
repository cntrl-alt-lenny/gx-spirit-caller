extern int data_02101ea0;
extern char data_0219f178[], data_0219f0b8[];
extern int OS_SetThreadPriority(char *thread, void *priority);

void CPS_SetThreadPriority(void *value) {
    data_02101ea0 = (int)value;
    OS_SetThreadPriority(data_0219f178, value);
    OS_SetThreadPriority(data_0219f0b8, value);
}
