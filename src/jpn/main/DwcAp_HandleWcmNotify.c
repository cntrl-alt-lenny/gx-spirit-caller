/* DwcAp_HandleWcmNotify: if p->f0==5 and p->f2!=0, set base[0xd14] by p->f8
 * (13->1,15->2,17->3,else 4); if p->f0==7, tail DwcAp_HandleFoundAccessPoint(p->f4).
 * base = DwcAp_GetWorkBlock(0x10).
 */
extern void *DwcAp_GetWorkBlock(int sel);
#include "../game/dwc_session.h"

extern void DwcAp_HandleFoundAccessPoint(DwcApFound *rec);

typedef struct {
    short f0;   /* ldrsh [r4]    */
    short f2;   /* ldrsh [r4,#2] */
    DwcApFound *f4;   /* ldr   [r4,#4] */
    int   f8;   /* ldr   [r4,#8] */
} Obj_d524;

void DwcAp_HandleWcmNotify(void *event) {
    Obj_d524 *p = event;
    char *base = DwcAp_GetWorkBlock(0x10);
    if (p->f0 == 5) {
        if (p->f2 == 0) return;
        switch (p->f8) {
        case 0xd:  base[0xd14] = 1; break;
        case 0xf:  base[0xd14] = 2; break;
        case 0x11: base[0xd14] = 3; break;
        default:   base[0xd14] = 4; break;
        }
    } else if (p->f0 == 7) {
        DwcAp_HandleFoundAccessPoint(p->f4);
    }
}
