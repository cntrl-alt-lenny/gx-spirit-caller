typedef struct {
    char _pad0[0xc];
    int xc;
    int x10;
    int x14;
    int x18;
    unsigned char x1c;
    unsigned char x1d;
    unsigned char x1e;
    char _pad1f[0x3];
    unsigned short x22;
    char _pad24[0xc];
} Rec;

extern Rec *gDwcDataWork;

void DwcData_ResetPlayerSlot(int idx) {
    if (gDwcDataWork == 0) {
        return;
    }
    gDwcDataWork[idx].xc = 0;
    gDwcDataWork[idx].x10 = 0;
    gDwcDataWork[idx].x14 = 0;
    gDwcDataWork[idx].x18 = 0;
    gDwcDataWork[idx].x1c = 0;
    if (gDwcDataWork[idx].x1d != 0) {
        gDwcDataWork[idx].x1d = 1;
    }
    gDwcDataWork[idx].x22 = 0;
}
