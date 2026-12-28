extern int gOwnIpAddress;
extern void send_arprequest(unsigned int ip);
extern void *inq_arpcache(int address);
extern void OS_Sleep(unsigned int delay);

void *arprequest(int value) {
    unsigned int outer;
    unsigned int inner;

    for (outer = 0; outer < 8; outer++) {
        send_arprequest(value);
        for (inner = 0; inner < 20; inner++) {
            void *result;

            if (gOwnIpAddress == 0) {
                return 0;
            }
            OS_Sleep(100);
            result = inq_arpcache(value);
            if (result != 0) {
                return result;
            }
        }
    }
    return 0;
}
