extern void DwcAp_DecodeKeyBytes(unsigned char *in, unsigned char *out);

void DwcAp_DeriveBytesFromName(void *ssid, void *key) {
    DwcAp_DecodeKeyBytes((unsigned char *)ssid + 12, key);
}
