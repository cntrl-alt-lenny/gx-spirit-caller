#include <nitro/wcm.h>
#include <nitro/wm_state.h>

typedef struct {
    unsigned short kind, state;
} Event;

extern void *gWcmWork;
extern void WcmWmcbConnect(Event *self);
extern void WcmNotify(int a, int b, int c, int d);
extern int WM_StartConnectEx(void (*callback)(Event *), void *buf, void *src, int flag,
    int extra);
extern int WM_PowerOn(int callback);
extern int WM_Disable(int callback);
extern int WM_SetBeaconIndication(int callback, int enabled);
extern int WM_SetWEPKeyEx(int callback, int a1, int a2, int a3);

void WcmWmcbCommon(Event *self) {
    int result = 20;

    switch (self->state) {
    case 0:
        switch ((int)self->kind) {
        case 3:
            result = WM_PowerOn((int)WcmWmcbCommon);
            break;
        case 4:
            switch (WM_Finish()) {
            case 0:
                WcmSetPhase(1);
                WcmNotify(0, 0, 0, 0x663);
                return;
            case 4:
            default:
                WcmSetPhase(11);
                WcmNotify(7, 0, 0, 0x66c);
                return;
            }
        case 5:
            WcmSetPhase(3);
            WcmNotify(0, 0, 0, 0x673);
            return;
        case 6:
            result = WM_Disable((int)WcmWmcbCommon);
            break;
        case 29:
            result = WM_SetBeaconIndication((int)WcmWmcbCommon, 0);
            break;
        case 25:
            result = WM_SetWEPKeyEx((int)WcmWmcbCommon, *(unsigned char *)((char *)gWcmWork +
                0x2250), *(unsigned char *)((char *)gWcmWork + 0x2251), (int)((char *)gWcmWork +
                0x2200));
            break;
            case 39: {
                int flag;
                unsigned short mode = ((*(unsigned int *)((char *)gWcmWork + 0x2264) &
                    0xc0000) == 0xc0000) ? 1 : 0;
                if ((*(unsigned int *)((char *)gWcmWork + 0x2264) & 0x30000) == 0x30000) {
                    flag = 0;
                } else {
                    flag = 1;
                }
                result = WM_StartConnectEx(WcmWmcbConnect, (char *)gWcmWork + 0x2140, 0, flag,
                    mode);
                break;
            }
        }
        switch (result) {
        case 2:
            return;
        case 8:
            WcmSetPhase(12);
            WcmNotify(1, *(short *)((char *)gWcmWork + 0x2280) == 5 ? (int)((char *)gWcmWork +
                0x2140) : 0, 0, 0x6af);
            return;
        case 3:
        default:
            WcmSetPhase(11);
            WcmNotify(7, *(short *)((char *)gWcmWork + 0x2280) == 5 ? (int)((char *)gWcmWork +
                0x2140) : 0, 0, 0x6b8);
            return;
        }
    case 1:
        WcmSetPhase(12);
        WcmNotify(1, *(short *)((char *)gWcmWork + 0x2280) == 5 ? (int)((char *)gWcmWork + 0x2140) :
            0, 0, 0x6de);
        return;
    case 2:
    case 3:
    case 4:
    default:
        WcmSetPhase(11);
        WcmNotify(7, *(short *)((char *)gWcmWork + 0x2280) == 5 ? (int)((char *)gWcmWork + 0x2140) :
            0, 0, 0x6e8);
        return;
    }
}
