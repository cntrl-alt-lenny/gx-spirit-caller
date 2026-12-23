/* func_02082050: u16 field at 0xc, returned <<3. */
int func_02082050(const unsigned short *p) {
    return (int)p[0xc / 2] << 3;
}
