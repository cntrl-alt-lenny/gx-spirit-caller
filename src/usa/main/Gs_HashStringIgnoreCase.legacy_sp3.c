extern unsigned char gCharToLowerTable[];
extern long long _u32_div_f(unsigned int a, unsigned int b);

int Gs_HashStringIgnoreCase(const signed char *s, unsigned int divisor) {
    int c = *s;
    unsigned int hash = 0;
    while (c != 0) {
        hash = 0x9ccf9319 * hash + ((c < 0 || c >= 0x80) ? c : gCharToLowerTable[c]);
        c = *++s;
    }
    return (int)(_u32_div_f(hash, divisor) >> 32);
}
