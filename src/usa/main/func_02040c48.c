extern void DWCi_BM_GetWiFiInfo(void *rec);
extern int DwcAuth_FormatDeviceFields(void *out, void *in);

int func_02040c48(void *a) {
    char buffer[0x18];
    DWCi_BM_GetWiFiInfo(buffer);
    return DwcAuth_FormatDeviceFields(a, buffer);
}
