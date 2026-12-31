unsigned int Mb_GetLargerValue(unsigned int a, unsigned int b) {
    if (b <= a) {
        b = a;
    }
    return b;
}
