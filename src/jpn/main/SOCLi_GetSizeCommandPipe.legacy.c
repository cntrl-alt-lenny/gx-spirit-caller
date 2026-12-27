/* SOCLi_GetSizeCommandPipe: return SOCLi_RoundUp4(a0->f3 << 2) + SOCLi_RoundUp4(a0->f0 u16).
 * Legacy 1.2/sp2p3. */
extern int SOCLi_RoundUp4(int);

int SOCLi_GetSizeCommandPipe(unsigned char *settings) {
    int x = SOCLi_RoundUp4(settings[3] << 2);
    int y = SOCLi_RoundUp4(*(unsigned short *)settings);

    return x + y;
}
