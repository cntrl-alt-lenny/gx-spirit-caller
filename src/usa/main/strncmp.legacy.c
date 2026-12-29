int strncmp(const unsigned char *left, const unsigned char *right, unsigned int count) {
    if (count == 0) {
        goto ret_zero;
    }
    do {
        unsigned char c2 = *right++;
        unsigned char c1 = *left++;

        if (c1 != c2) {
            return c1 - c2;
        }
        if (c1 == 0) {
            goto ret_zero;
        }
        count--;
    } while (count != 0);
ret_zero:
    return 0;
}
