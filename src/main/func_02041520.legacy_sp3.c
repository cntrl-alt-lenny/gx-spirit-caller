/* func_02041520: take bit 15 out of a set of error flags. DwcHttp_RunRequestThread gives it to its secure
 * connection as a callback. */
unsigned int func_02041520(unsigned int errors) {
    if (errors & 0x8000) errors &= ~0x8000;
    return errors;
}
