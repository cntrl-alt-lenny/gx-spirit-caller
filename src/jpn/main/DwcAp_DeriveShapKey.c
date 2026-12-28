extern void DwcAp_DecodeShapData(void *in, unsigned char *out);
extern void DwcAp_CopyDigestSlice(const void *data, void *out);

void DwcAp_DeriveShapKey(void *ssid, void *key) {
    unsigned char decoded[24];

    DwcAp_DecodeShapData(ssid, decoded);
    DwcAp_CopyDigestSlice(decoded, key);
}
