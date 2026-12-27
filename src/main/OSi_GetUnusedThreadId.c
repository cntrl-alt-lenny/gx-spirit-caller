extern unsigned int data_021a63c0;

unsigned int OSi_GetUnusedThreadId(void) {
    return ++data_021a63c0;
}
