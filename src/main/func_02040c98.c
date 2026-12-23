extern void DWCi_BM_GetWiFiInfo(void *out);
extern void func_020409d8(void *a, void *buf);

void func_02040c98(void *a) {
    char buffer[0x18];
    DWCi_BM_GetWiFiInfo(buffer);
    func_020409d8(a, buffer);
}
