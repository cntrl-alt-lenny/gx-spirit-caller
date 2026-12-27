#include <nitro/os_cache.h>
#include <nitro/wcm.h>

typedef struct {
    unsigned short pad0, state, pad4, pad6, kind, mask, padc, count;
    char *items[16];
    unsigned short ids[16];
} ScanCallback;

typedef struct {
    int f0;
    unsigned short f4, f6, f8;
    unsigned char bytes[6];
    unsigned short mode, len;
    unsigned char data[32];
    unsigned short extra;
} ScanParam;

extern void *gWcmWork;
extern int WcmCountBits(unsigned int x);
extern int OsCountZeroBits(unsigned int x);
extern void WcmWmcbEndScan(void *self);
extern void WcmNotifyEx(unsigned short a, unsigned short b, int c, int d, int e);
extern void WcmNotify(int a, int b, int c, int d);
extern unsigned short WcmGetNextScanChannel(int x);
extern void WCMi_EntryApList(char *a, int b);
extern int WM_EndScan(int callback);
extern int WM_StartScanEx(void (*callback)(ScanCallback *), ScanParam *msg);
extern long long _u32_div_f(unsigned int a, unsigned int b);
#define G(off) (*(int *)((char *)gWcmWork + off))
#define H(off) (*(unsigned short *)((char *)gWcmWork + off))

void WcmWmcbScanEx(ScanCallback *self) {
    int result = 20;
    int i;
    unsigned int n;
    int count;

    switch (self->state) {
    case 0:
        if (G(0x2260) == 5) {
            WcmSetPhase(6);
            WcmNotify(0, 0, 0, 0x704);
        }
        switch (G(0x2260)) {
        case 6:
            H(0x2280) = 7;
            if (self->kind == 5) {
                DC_InvalidateRange((void *)G(0x2288), H(0x228c));
                for (i = 0; i < self->count; i++) {
                    WCMi_EntryApList(self->items[i], self->ids[i]);
                    WcmNotifyEx(7, 0, (int)self->items[i], (int)self, 0x71a);
                }
            }
            if ((G(0x2264) & 0xc00000) == 0xc00000 && (count = WcmCountBits(G(0x2264) &
                0x3ffe)) != 0) {
                n = G(0x2284);
                if ((int)(_u32_div_f(n, count) >> 32) == 0) {
                    WcmNotifyEx(8, 0, n, 0, 0x728);
                }
            }
            H(0x228e) = (1 << WcmGetNextScanChannel((unsigned short)(32 -
                OsCountZeroBits(self->mask)))) >> 1;
            DC_InvalidateRange((void *)G(0x2288), H(0x228c));
            G(0x2284)++;
            result = WM_StartScanEx(WcmWmcbScanEx, (ScanParam *)((char *)gWcmWork + 0x2288));
            break;
        case 7:
            result = WM_EndScan((int)WcmWmcbEndScan);
            break;
        case 13:
            WcmWmReset();
            return;
        }
        switch (result) {
        case 2:
            return;
        case 8:
            WcmSetPhase(12);
            WcmNotify(1, 0, 0, 0x753);
            return;
        case 3:
        default:
            WcmSetPhase(11);
            WcmNotify(7, 0, 0, 0x75c);
            return;
        }
    case 1:
        WcmWmReset();
        return;
    case 2:
    case 3:
    case 4:
    default:
        WcmSetPhase(11);
        WcmNotify(7, 0, 0, 0x76d);
        return;
    }
}
