#include <nitro/wcm.h>

extern void WcmNotify(int result, int bssDesc, int detail, int line);

void WcmWmcbEndScan(void *self) {
    switch (*(unsigned short *)((char *)self + 0x2)) {
    case 0:
        WcmSetPhase(3);
        WcmNotify(0, 0, 0, 0x783);
        return;
    case 1:
        WcmWmReset();
        return;
    case 2:
    case 3:
    case 4:
    default:
        WcmSetPhase(0xb);
        WcmNotify(7, 0, 0, 0x793);
        return;
    }
}
