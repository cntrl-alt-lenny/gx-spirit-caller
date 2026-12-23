#include <nitro/wm_state.h>

typedef struct {
    unsigned char pad0[0x1500];
    unsigned char pad1500[0x764];
    int f2264;
    unsigned char pad2268[0x1c];
} Pre;
typedef struct {
    unsigned char pad[0x2264];
    int f2264;
    unsigned short f2268;
    unsigned char pad226a[0x1a];
    int f2284;
    int f2288;
    unsigned short f228c;
    unsigned short f228e;
    unsigned short f2290;
    char mac[6];
    unsigned short f2298;
    unsigned short f229a;
    char name[0x20];
} GxState;
extern GxState *data_021a07ac;
extern unsigned char data_020bed78[];
extern unsigned char data_020bed88[];
extern unsigned char data_020bed90[];
extern unsigned int WCM_UpdateOption(unsigned int flags);
extern unsigned short WcmGetNextScanChannel(int x);
extern void func_02094688(void *src, void *dst, int n);
void WcmEditScanExParam(char *a, unsigned char *b,unsigned int c) {
    unsigned short v;
    WCM_UpdateOption(c);
    data_021a07ac->f2288 = (int)((char *)data_021a07ac + 0x1500);
    data_021a07ac->f228c = 0x400;
    data_021a07ac->f228e = (1 << WcmGetNextScanChannel(0)) >> 1;
    v = data_021a07ac->f2268;
    if (v == 0) {
        v = WM_GetDispersionScanPeriod();
    }
    data_021a07ac->f2290 = v;
    data_021a07ac->f2298 = (data_021a07ac->f2264 & 0x300000) != 0x300000;
    if (a == 0) {
        func_02094688(data_020bed88, data_021a07ac->mac, 6);
    } else {
        func_02094688(a, data_021a07ac->mac, 6);
    }
    if (b == 0 || b == data_020bed90) {
        func_02094688(data_020bed90, data_021a07ac->name, 0x20);
        data_021a07ac->f229a = 0;
    } else {
        int i;
        func_02094688(b, data_021a07ac->name, 0x20);
        for (i = 0; i < 0x20; i++) {
            if (*b == 0) break;
            b++;
        }
        data_021a07ac->f229a = i;
    }
    data_021a07ac->f2284 = 0;
}
