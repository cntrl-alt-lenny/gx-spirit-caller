extern void DWCi_BM_GetWiFiInfo(void *out);
extern int func_02040988(void *a, void *buf);

int func_02040c48(void *a) {
    char buffer[0x18];
    DWCi_BM_GetWiFiInfo(buffer);
    return func_02040988(a, buffer);
}
