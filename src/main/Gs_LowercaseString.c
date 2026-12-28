extern unsigned char gCharToLowerTable[];

char *Gs_LowercaseString(char *str) {
    char *start = str;
    int c;
    while ((c = *(signed char *)str) != 0) {
        *str++ = (c < 0 || c >= 0x80) ? c : gCharToLowerTable[c];
    }
    return start;
}
