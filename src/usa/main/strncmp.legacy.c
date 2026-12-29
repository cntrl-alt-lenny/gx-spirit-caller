int strncmp(const unsigned char *left, const unsigned char *right, unsigned int count) {
    while (count != 0) {
        unsigned char rightByte = *right++;
        unsigned char leftByte = *left++;

        if (leftByte != rightByte) {
            return leftByte - rightByte;
        }
        if (leftByte == 0) {
            break;
        }
        count--;
    }
    return 0;
}
