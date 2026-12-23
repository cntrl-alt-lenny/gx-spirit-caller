typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 unused00[4];
    u8 bssid[6];
    u16 ssidLength;
    u8 ssid[32];
    u8 unused2C[0x94];
} ScanDescriptor;

typedef struct {
    u8 unused00[0xe];
    u16 count;
    ScanDescriptor *descriptors[16];
} ScanResults;

typedef struct {
    u8 bssid[6];
    u8 active;
} AccessPoint;

typedef struct {
    u8 unused00[0x1300];
    AccessPoint points[16];
    void (*callback)(int);
} WirelessContext;

extern u8 data_ov004_02209910[];
extern u8 data_ov004_02209918[];
extern WirelessContext *data_ov004_02293c40;
extern void func_020928cc(void *addr, unsigned int size);
extern void func_02094688(const void *src, void *dst, unsigned int size);
extern int func_020a7440(unsigned char *p0, unsigned char *p1, int count);

void func_ov004_021f9af8(ScanResults *results) {
    ScanDescriptor *desc;
    int i, j;
    AccessPoint *point;
    WirelessContext *ctx;

    for (i = 0; i < results->count; i++) {
        desc = results->descriptors[i];
        func_020928cc(desc, sizeof(ScanDescriptor));
        if (func_020a7440(desc->ssid, data_ov004_02209918, 8) != 0) {
            continue;
        }

        j = 0;
        point = data_ov004_02293c40->points;
        ctx = data_ov004_02293c40;
        for (;;) {
            if (func_020a7440(desc->bssid, point->bssid, 6) == 0) {
                if (ctx->points[j].active == 0 && (desc->ssid[9] & 1)) {
                    if (ctx->callback != 0) {
                        ctx->callback(1);
                    }
                    return;
                }
                break;
            }
            point++;
            if (++j < 16) {
                continue;
            }
            for (j = 0; j < 16; j++) {
                if (func_020a7440(ctx->points[j].bssid, data_ov004_02209910, 6) == 0) {
                    func_02094688(desc->bssid, ctx->points[j].bssid, 6);
                    data_ov004_02293c40->points[j].active = (desc->ssid[9] & 1) ? 1 : 0;
                    break;
                }
            }
            break;
        }
    }
}
