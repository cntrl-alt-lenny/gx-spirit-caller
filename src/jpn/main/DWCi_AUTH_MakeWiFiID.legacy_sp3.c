typedef struct {
    unsigned long long a;
    unsigned long long b;
    int valid;
} Ids;

extern int DWCi_AUTH_GetNewWiFiInfo(Ids *rec);
extern int DWCi_BM_SetWiFiInfo(Ids *ids, void *page);

int DWCi_AUTH_MakeWiFiID(void *arg) {
    Ids ids;
    if (DWCi_AUTH_GetNewWiFiInfo(&ids) == 0) {
        return 0;
    }
    return DWCi_BM_SetWiFiInfo(&ids, arg) != 0;
}
