/* DwcAp_GetErrorCode: 2-deref read of word at offset 0xc. */

extern char *gDwcApContext;
int DwcAp_GetErrorCode(void) {
    return *(int *)(gDwcApContext + 0xc);
}
