/* DwcAp_GetState: 2-deref byte read at offset 0x9. */

extern char *data_0219d9c8;
unsigned int DwcAp_GetState(void) {
    return (unsigned char)data_0219d9c8[0x9];
}
