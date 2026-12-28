/* OS_GetConsoleType: set and return the console type. */
extern unsigned int gOsConsoleType;

unsigned int OS_GetConsoleType(void) {
    gOsConsoleType = 0x82000001;
    return gOsConsoleType;
}
