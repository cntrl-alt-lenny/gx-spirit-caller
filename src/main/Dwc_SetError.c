/* Dwc_SetError: guarded dual-store. If the gate global != 9, latch the two
 * args into the (dac0,dac4) pair. Sibling of Dwc_ClearError (the zero-store). */
extern int gDwcErrorKind;
extern int gDwcErrorCode;

void Dwc_SetError(int a0, int a1) {
    if (gDwcErrorKind != 9) {
        gDwcErrorKind = a0;
        gDwcErrorCode = a1;
    }
}
