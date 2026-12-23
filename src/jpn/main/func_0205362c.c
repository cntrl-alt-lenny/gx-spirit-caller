/* func_0205362c: extract bits [31:11] of `*p` (`(*p >> 11) & 0x1fffff`). */

unsigned int func_0205362c(unsigned int *p) {
    return (*p >> 11) & 0x1fffff;
}
