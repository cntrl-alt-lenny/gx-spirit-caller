unsigned int invert_checksum(unsigned int sum) {
    unsigned int x = (sum ^ 0xffff) & 0xffff;
    return x ? x : 0xffff;
}
