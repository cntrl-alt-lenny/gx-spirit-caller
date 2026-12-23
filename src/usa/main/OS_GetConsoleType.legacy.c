/* OS_GetConsoleType: set and return the console type. */
extern unsigned int data_021023d0;

unsigned int OS_GetConsoleType(void) {
    data_021023d0 = 0x82000001;
    return data_021023d0;
}
