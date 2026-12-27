#include <nitro/wcm.h>

typedef struct {
    char pad_00[0x2];
    unsigned short state;
} Obj_0207a1dc_t;

extern void *gWcmWork;
extern void WcmWmcbDisconnect(void *self);
extern void WcmNotify(int a, void *b, int c, int d);
extern int WM_Disconnect(void *callback, int index);

void WcmWmcbEndDCF(Obj_0207a1dc_t *a) {
    switch (a->state) {
    case 0: {
        int result;

        if (*(int *) ((char *) gWcmWork + 0x2000 + 0x260) == 0xc) {
            WcmSetPhase(0xa);
            WcmWmReset();
            return;
        }

        result = WM_Disconnect((void *) WcmWmcbDisconnect, 0);

        if (result == 2) {
            return;
        }
        if (result == 3) {
            goto case0_mode_a;
        }
        if (result != 8) {
            goto case0_other;
        }

        WcmSetPhase(0xc);
        WcmNotify(1, (char *) gWcmWork + 0x2140, 0, 0x8b4);
        return;

    case0_mode_a:
        WcmSetPhase(0xa);
        WcmWmReset();
        return;

    case0_other:
        WcmSetPhase(0xb);
        WcmNotify(7, (char *) gWcmWork + 0x2140, 0, 0x8c0);
        return;
    }

    case 1:
    case 3:
        WcmSetPhase(0xa);
        WcmWmReset();
        return;

    default:
    case 2:
    case 4:
        WcmSetPhase(0xb);
        WcmNotify(7, (char *) gWcmWork + 0x2140, 0, 0x8d3);
        return;
    }
}
