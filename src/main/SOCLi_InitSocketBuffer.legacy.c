/* SOCLi_InitSocketBuffer: a1->f4 = a2 ? a0 : 0; a1->f0 = a2; return a0 + SOCLi_RoundUp4(a2).
 * STYLE-A epilogue (legacy 1.2/sp2p3). */
extern int SOCLi_RoundUp4(int);

int SOCLi_InitSocketBuffer(int buffer, int *descriptor, int size) {
    descriptor[1] = size ? buffer : 0;
    descriptor[0] = size;
    return buffer + SOCLi_RoundUp4(size);
}
