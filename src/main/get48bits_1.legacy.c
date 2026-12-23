/* get48bits_1: the digit at `digit` as the top of a 48-bit number (16-bit digits, big numbers of
 * the cipher library). get48bits_2 and get48bits_3 also take the one or two digits below. */
unsigned long long get48bits_1(unsigned short *digit) {
    return (unsigned long long)*digit << 32;
}
