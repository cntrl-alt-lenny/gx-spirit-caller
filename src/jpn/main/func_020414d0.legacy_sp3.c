/* func_020414d0: take bit 15 out of a set of error flags. func_02041928 gives it to its secure
 * connection as a callback. */
unsigned int func_020414d0(unsigned int errors) {
    if (errors & 0x8000) errors &= ~0x8000;
    return errors;
}
