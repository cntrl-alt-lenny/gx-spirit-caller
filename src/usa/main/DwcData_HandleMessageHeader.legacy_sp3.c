typedef struct {
    char _pad0[0x4];
    int x4;
    int x8;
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
extern unsigned char DwcData_GetReceiveState(int playerId);
extern int DwcData_GetMessageType(void *message);
extern void MI_CpuCopyBytes(void *src, void *dst, int n);

void DwcData_HandleMessageHeader(int idx, void *msg, int len) {
    Rec *rec = &gDwcDataWork[idx];
    int buf[2];
    int kind;

    rec->x1e = DwcData_GetReceiveState(idx);
    kind = DwcData_GetMessageType(msg);
    switch (kind) {
    case 1:
        if (len != 8) {
            return;
        }
        MI_CpuCopyBytes(msg, buf, 8);
        rec->x18 = buf[0];
        rec->x10 = 0;
        if (rec->x4 != 0 && rec->x8 >= rec->x18) {
            rec->x1d = 2;
            break;
        }
        rec->x1d = 4;
        break;
    case 2:
    case 3:
    case 4:
        rec->x1d = 3;
        break;
    }
    rec->x22 = kind;
}
