extern unsigned char *gMbCommWork;

int Mb_HasStarted(void) {
    return gMbCommWork[0x50d] == 1;
}
