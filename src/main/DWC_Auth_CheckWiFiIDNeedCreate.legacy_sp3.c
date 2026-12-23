extern void DWCi_BM_GetWiFiInfo(void *out);

typedef struct {
    long long field_0;
    long long field_8;
    int field_10;
} func_02044c10_buf_t;

int DWC_Auth_CheckWiFiIDNeedCreate(void) {
    func_02044c10_buf_t buf;
    DWCi_BM_GetWiFiInfo(&buf);
    if (buf.field_8 == 0) {
        if (buf.field_0 == 0) {
            return 1;
        }
    }
    return 0;
}
