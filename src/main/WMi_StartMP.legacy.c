/* WMi_StartMP: validates a bunch of preconditions on a context
 * (returned by WMi_GetSystemWork()->field4), then builds a 0x30-byte
 * request packet (0xe tag, param1/param2>>1/param3/param4, plus a
 * 0x1c-byte payload copied from param5) and submits it via
 * WMi_SendCommandDirect. Returns an error code from the first failing check,
 * or 2 on submit failure, or the submit's own nonzero result.
 */
#include <nitro/mi.h>
#include <nitro/os_cache.h>
#include <nitro/wm.h>

extern int WM_GetMPReceiveBufferSize(void);
extern int WM_GetMPSendBufferSize(void);
extern void WMi_SetCallbackTable(int code, void *param0);
extern int WMi_SendCommandDirect(void *buf, int size);

int WMi_StartMP(void *param0, void *param1, int param2, int param3,
                   unsigned short param4, void *param5)
{
    char *r5;
    int rc;

    r5 = *(char **)((char *)WMi_GetSystemWork() + 4);

    rc = WMi_CheckStateEx(2, 7, 8);
    if (rc != 0) {
        return rc;
    }

    DC_InvalidateRange(r5 + 0x188, 2);
    DC_InvalidateRange(r5 + 0xc6, 2);

    if (*(unsigned short *)(r5 + 0x188) != 0) {
        if (*(unsigned short *)(r5 + 0xc6) != 1) {
            return 3;
        }
    }

    DC_InvalidateRange(r5 + 0xc, 4);
    if (*(int *)(r5 + 0xc) == 1) {
        return 3;
    }

    if ((param2 & 0x3f) != 0) {
        return 6;
    }
    if ((param4 & 0x1f) != 0) {
        return 6;
    }

    DC_InvalidateRange(r5 + 0x9c, 2);
    if (*(unsigned short *)(r5 + 0x9c) == 0) {
        if (param2 < WM_GetMPReceiveBufferSize()) {
            return 6;
        }
        if (param4 < WM_GetMPSendBufferSize()) {
            return 6;
        }
    }

    WMi_SetCallbackTable(0xe, param0);

    {
        struct {
            unsigned short f0;
            unsigned short pad;
            void *f4;
            int f8;
            int fc;
            int f10;
            char f14[0x1c];
        } buf;

        Fill32(0, &buf, 0x30);
        buf.f0 = 0xe;
        buf.f4 = param1;
        buf.f8 = (unsigned int)param2 >> 1;
        buf.fc = param3;
        buf.f10 = param4;
        Copy32(param5, buf.f14, 0x1c);

        rc = WMi_SendCommandDirect(&buf, 0x30);
    }

    return (rc == 0) ? 2 : rc;
}
