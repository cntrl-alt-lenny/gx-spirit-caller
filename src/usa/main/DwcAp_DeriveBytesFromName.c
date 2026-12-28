/* DwcAp_DeriveBytesFromName: thunk — `DwcAp_DecodeKeyBytes(p + 0xc)`. */

extern void DwcAp_DecodeKeyBytes(unsigned char *in, unsigned char *out);

void DwcAp_DeriveBytesFromName(void *p, void *arg1) {
    DwcAp_DecodeKeyBytes((char *)p + 0xc, arg1);
}
