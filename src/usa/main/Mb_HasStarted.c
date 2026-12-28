/* Mb_HasStarted: returns 1 iff `gMbCommWork.p->byte_50d == 1`. */

extern unsigned char *gMbCommWork;

int Mb_HasStarted(void) {
    return gMbCommWork[0x50d] == 1;
}
