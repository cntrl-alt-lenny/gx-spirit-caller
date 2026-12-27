/* The sign selects whether to lighten or darken. Zero disables the effect. */
void GXx_SetMasterBrightness_(unsigned short *reg, int brightness) {
    if (brightness == 0) {
        *reg = 0;
        return;
    }
    if (brightness > 0) {
        *reg = brightness | 0x4000;
        return;
    }
    *reg = (-brightness) | 0x8000;
}
