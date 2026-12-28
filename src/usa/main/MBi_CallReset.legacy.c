#include "../game/wireless_library.h"

extern unsigned char *gMbCommWork;

extern void Mb_ReportWirelessError(unsigned short, int);

int MBi_CallReset(void) {
    int r = WM_Reset(*(WmCallback *)(gMbCommWork + 0x508));

    Mb_ReportWirelessError(1, r);
    if (r == WM_ERRCODE_OPERATING) {
        r = WM_ERRCODE_SUCCESS;
    }
    return r;
}
