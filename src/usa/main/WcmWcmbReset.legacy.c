#include <nitro/wcm.h>

typedef struct {
    unsigned short kind, state;
} Event;

typedef struct {
    char pad[0x2170];
    unsigned short flags;
    char pad2[0xee];
    int state;
    unsigned int bits;
    char pad3[3];
    unsigned char field;
    char pad4[0x16];
    unsigned short field2;
    char pad5[0x74];
    unsigned short value;
} State;

extern State *gWcmWork;
extern void WcmWmcbConnect(Event *self);
extern void WcmWmcbCommon(Event *self);
extern void WcmNotify(int a, int b, int c, int d);
extern int WM_StartConnectEx(void (*callback)(Event *), void *buf, void *src, int flag,
    unsigned short extra);
extern int WM_PowerOff(int callback);
#define G(off) (*(int *)((char *)gWcmWork + (off)))
#define H(off) (*(unsigned short *)((char *)gWcmWork + (off)))
#define B(off) (*(unsigned char *)((char *)gWcmWork + (off)))

void WcmWcmbReset(Event *self) {
    int result;
    unsigned short value;

    if (self->state == 0) {
        gWcmWork->field = 0;
        gWcmWork->field2 = 0;
        switch (gWcmWork->state) {
        case 5:
        case 6:
            WcmSetPhase(3);
            WcmNotify(1, 0, 0, 0x8f5);
            return;
        case 7:
            WcmSetPhase(3);
            WcmNotify(0, 0, 0, 0x8fb);
            return;
        case 8:
            value = gWcmWork->value;
            gWcmWork->value = 0;
            if (value == 0x12 && (gWcmWork->flags & 0x24) != 0x24) {
                unsigned short mode;
                int flag;

                gWcmWork->flags |= 0x24;
                mode = (gWcmWork->bits & 0xc0000) == 0xc0000 ? 1 : 0;
                flag = (gWcmWork->bits & 0x30000) == 0x30000 ? 0 : 1;
                result = WM_StartConnectEx(WcmWmcbConnect, (char *)gWcmWork + 0x2140, 0, flag,
                    mode);
                switch (result) {
                case 2:
                    return;
                case 8:
                    WcmSetPhase(12);
                    WcmNotify(1, (int)((char *)gWcmWork + 0x2140), value, 0x91c);
                    return;
                case 3:
                default:
                    WcmSetPhase(11);
                    WcmNotify(7, (int)((char *)gWcmWork + 0x2140), value, 0x925);
                    return;
                }
            }
            WcmSetPhase(3);
            WcmNotify(1, (int)((char *)gWcmWork + 0x2140), value, 0x92d);
            return;
        case 9:
        case 12:
            WcmSetPhase(3);
            WcmNotify(0, (int)((char *)gWcmWork + 0x2140), 1, 0x935);
            return;
        case 10:
            WcmSetPhase(3);
            WcmNotify(0, (int)((char *)gWcmWork + 0x2140), 0, 0x93c);
            return;
        case 13:
            result = WM_PowerOff((int)WcmWmcbCommon);
            switch (result) {
            case 2:
                return;
            case 8:
                WcmSetPhase(12);
                WcmNotify(1, 0, 0, 0x94a);
                return;
            case 3:
            default:
                WcmSetPhase(11);
                WcmNotify(7, 0, 0, 0x953);
                return;
            }
        default:
            WcmSetPhase(11);
            WcmNotify(7, 0, gWcmWork->state, 0x959);
            return;
        }
    }
    WcmSetPhase(11);
    WcmNotify(7, 0, 0, 0x960);
}
