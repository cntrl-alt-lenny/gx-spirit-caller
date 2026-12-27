typedef struct {
    unsigned long long a;
    unsigned long long b;
    unsigned short info;
    char tail[2];
} Record;

typedef struct {
    unsigned long long a;
    unsigned long long b;
} Ids;

extern void DWCi_BM_GetWiFiInfo(Record *rec);
extern int DWCi_BM_SetWiFiInfo(Ids *ids, void *page);

int func_02044e08(Ids *ids, void *arg) {
    Record rec;
    DWCi_BM_GetWiFiInfo(&rec);
    ids->a = ids->b;
    ids->b = rec.b;
    return DWCi_BM_SetWiFiInfo(ids, arg) != 0;
}
