/* WcmWmcbEndDCF: dispatches on a->state (u16) via a 5-entry jump
 * table (0-4). Case 0 further dispatches on
 * WM_Disconnect(WcmWmcbDisconnect, 0)'s result (2/3/8/other). Cases 1
 * and 3 share one simple block; cases 2, 4, and out-of-range (>4,
 * via the addls fallthrough) all share another (S-2: default/last-
 * numbered cases grouped at the end of the switch to match the jump
 * table's actual body layout, same convention as Scene_FollowStoryFromAcademy.c).
 *
 * legacy (sp2p3) routing: every exit is a separate pop{lr}+bx lr
 * (2-step, Style A) in the .s, not a fused pop{regs,pc}.
 */

#include <nitro/wcm.h>

typedef struct {
    char pad_00[0x2];
    unsigned short state;
} Obj_0207a1dc_t;

extern void *gWcmWork;
extern void WcmWmcbDisconnect(void *self);
extern void WcmNotify(int a, void *b, int c, int d);
extern int WM_Disconnect(void *fn, int x);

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
