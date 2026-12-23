/* func_02082044: u16 field at 0x1c, returned <<3. */
int func_02082044(const unsigned short *p) {
    return (int)p[0x1c / 2] << 3;
}
