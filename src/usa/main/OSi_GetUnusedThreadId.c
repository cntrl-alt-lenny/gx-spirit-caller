extern unsigned int gOsLastThreadId;

unsigned int OSi_GetUnusedThreadId(void) {
    return ++gOsLastThreadId;
}
