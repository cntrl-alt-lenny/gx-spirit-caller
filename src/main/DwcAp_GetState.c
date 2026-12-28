/* DwcAp_GetState: 2-deref byte read at offset 0x9. */

extern char *gDwcApContext;
unsigned int DwcAp_GetState(void) {
    return (unsigned char)gDwcApContext[0x9];
}
