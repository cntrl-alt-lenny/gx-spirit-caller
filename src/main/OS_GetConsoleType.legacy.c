/* OS_GetConsoleType: set and return the console type. */
extern unsigned int data_021024b0;

unsigned int OS_GetConsoleType(void) {
    data_021024b0 = 0x82000001;
    return data_021024b0;
}
