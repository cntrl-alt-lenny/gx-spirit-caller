#include <nitro/os_cache.h>
#include <nitro/os_irq.h>
#include <nitro/wcm.h>

typedef unsigned char u8;
typedef struct {
    int f0;
    unsigned short f4, f6, f8;
    unsigned char bytes[6];
    unsigned short mode, len;
    unsigned char data[32];
    unsigned short extra;
} ScanParam;

typedef struct {
    u8 pad[0x2260];
    int state;
    u8 pad2[0x1c];
    unsigned short result;
    u8 pad3[2];
    int count;
    ScanParam msg;
} Context;

typedef struct {
    unsigned short pad0, state, pad4, pad6, kind, mask, padc, count;
    char *items[16];
    unsigned short ids[16];
} ScanCallback;

extern Context *gWcmWork;
extern void WcmEditScanExParam(void *a, void *b, unsigned int c);
extern void WcmWmcbScanEx(ScanCallback *self);
extern int WM_StartScanEx(void (*callback)(ScanCallback *), ScanParam *msg);

int WCM_BeginSearchAsync(void *a, void *b, unsigned int c) {
    int mask = OS_DisableIrq();
    Context *ctx = gWcmWork;

    if (ctx == 0) {
        OS_RestoreIrq(mask);
        return 1;
    }
    switch (ctx->state) {
    case 5:
        WcmEditScanExParam(a, b, c);
        OS_RestoreIrq(mask);
        return 2;
    case 6:
        WcmEditScanExParam(a, b, c);
        OS_RestoreIrq(mask);
        return 0;
    default:
        OS_RestoreIrq(mask);
        return 1;
    case 3:
        WcmEditScanExParam(a, b, c);
        break;
    }
    DC_InvalidateRange((void *)gWcmWork->msg.f0, gWcmWork->msg.f4);
    gWcmWork->count++;
    switch (WM_StartScanEx(WcmWmcbScanEx, &gWcmWork->msg)) {
    case 2:
        WcmSetPhase(5);
        gWcmWork->result = 3;
        break;
    case 8:
        OS_RestoreIrq(mask);
        return 4;
    case 3:
    default:
        WcmSetPhase(11);
        OS_RestoreIrq(mask);
        return 7;
    }
    OS_RestoreIrq(mask);
    return 3;
}
