typedef struct {
    char           _0[0xc];
    unsigned char  name[0x20];
    unsigned short flags;
} entry_0203d2e8_t;

typedef struct {
    char          _0[0xd0c];
    unsigned char mode : 4;
    unsigned char _hi : 4;
} game_0203d2e8_t;

extern void *DwcAp_GetWorkBlock(int sel);
extern int DwcAp_IsUsbAccessPoint(int a0);
extern int DwcAp_HasShapMarker(int arg0);

static inline int IsFlag10_0203d2e8(entry_0203d2e8_t *rec) {
    unsigned char bit = (rec->flags >> 4) & 1;

    return bit;
}

int DwcAp_GetUsbOrShapKind(entry_0203d2e8_t *rec) {
    game_0203d2e8_t *g = DwcAp_GetWorkBlock(0x10);

    if ((g->mode == 0 || g->mode == 4) && IsFlag10_0203d2e8(rec) == 1) {
        if (DwcAp_IsUsbAccessPoint((int)rec->name) == 1) {
            return 6;
        }
    }
    if ((g->mode == 0 || g->mode == 5) && IsFlag10_0203d2e8(rec) == 1) {
        if (DwcAp_HasShapMarker((int)rec->name) == 1) {
            return 7;
        }
    }
    return -1;
}
