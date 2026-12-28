extern void DwcAp_DecodeShapData(void *in, unsigned char *out);
extern void DwcAp_CopyDigestSlice(const void *data, void *out);

void DwcAp_DeriveShapKey(void *arg0, void *arg1) {
    char local[0x18];
    DwcAp_DecodeShapData(arg0, local);
    DwcAp_CopyDigestSlice(local, arg1);
}
