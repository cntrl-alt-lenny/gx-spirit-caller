typedef struct {
    unsigned long long a;
    unsigned long long b;
    unsigned short info;
    char tail[2];
} Record;

typedef struct {
    unsigned long long a;
    unsigned long long b;
    int valid;
} Ids;

extern void DWCi_BM_GetWiFiInfo(Record *rec);

void DWC_Auth_GetId(Ids *out) {
    Record rec;
    DWCi_BM_GetWiFiInfo(&rec);
    out->a = rec.a;
    out->b = rec.b;
    if (rec.a == 0) {
        out->valid = 0;
    } else {
        out->valid = 1;
    }
}
