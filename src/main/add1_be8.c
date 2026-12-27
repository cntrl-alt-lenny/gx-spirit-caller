/* Adds 1 to the 8-byte big-endian number that ends just before p. */
void add1_be8(unsigned char *p) {
    int n = 8;

    do {
        unsigned char v = (unsigned char)(*--p + 1);

        *p = v;
        if (v != 0) {
            return;
        }
    } while (--n != 0);
}
