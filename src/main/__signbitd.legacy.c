/* __signbitd: is x negative? The sign bit of a double (C library). */
int __signbitd(double x) {
    return ((int *)&x)[1] & 0x80000000;
}
