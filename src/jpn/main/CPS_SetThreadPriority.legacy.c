extern int data_02101dc0;
extern char data_0219f098[], data_0219efd8[];
extern int OS_SetThreadPriority(char *thread, void *priority);

void CPS_SetThreadPriority(void *value) {
    data_02101dc0 = (int)value;
    OS_SetThreadPriority(data_0219f098, value);
    OS_SetThreadPriority(data_0219efd8, value);
}
