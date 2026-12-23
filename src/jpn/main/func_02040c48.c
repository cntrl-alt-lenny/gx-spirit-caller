extern void DWCi_BM_GetWiFiInfo(void *out);
extern void func_02040988(void *a, void *buf);

void func_02040c48(void *a) {
    char buffer[0x18];
    DWCi_BM_GetWiFiInfo(buffer);
    func_02040988(a, buffer);
}
