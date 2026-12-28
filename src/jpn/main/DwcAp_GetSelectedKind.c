extern unsigned int DwcAp_GetState(void);
extern unsigned char *gDwcApContext;

int DwcAp_GetSelectedKind(void) {
    int result = 0xff;
    unsigned int r = DwcAp_GetState();
    if (r >= 10 && r <= 16) {
        result = gDwcApContext[0x17];
    }
    return result;
}
