int func_ov000_021b1a0c(const signed char *str) {
    int length = 0;

    if (str == 0) {
        return length;
    }
    while (*str++ != 0) {
        length++;
    }
    return length;
}
