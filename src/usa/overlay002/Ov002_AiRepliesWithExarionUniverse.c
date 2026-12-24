/* Ov002_AiRepliesWithExarionUniverse: fill an 11-int stack buffer via
 * func_ov002_0227afa0(CD3F4->f_4, CD3F4->f_20, buf), then compare
 * (Ov002_GetSlotAttack(CD3F4->f_0, CD3F4->f_1c) - 0x190) against
 * buf[6] (the buffer's +0x18 slot), signed.
 */
#include "ov002_core.h"

extern void func_ov002_0227afa0(int a, int b, int *out);
extern int Ov002_GetSlotAttack(int a, int b);

int Ov002_AiRepliesWithExarionUniverse(void) {
    int buf[11];
    int x;

    func_ov002_0227afa0(*(int *)(gOv002_Battle + 0x4),
                         *(int *)(gOv002_Battle + 0x20), buf);
    x = Ov002_GetSlotAttack(*(int *)(gOv002_Battle + 0x0),
                             *(int *)(gOv002_Battle + 0x1c));
    return (x - 0x190) > buf[6];
}
