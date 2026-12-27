/* func_0203c13c: helper1 + cond helper2 + return helper1_ret.
 *
 *     push {r4, lr}
 *     ldr r0, [pool]; mov r1, #0
 *     bl NNS_FndGetNextListObject(&data, 0)
 *     movs r4, r0; beq L_end
 *     ldr r0, [pool]; mov r1, r4
 *     bl NNS_FndRemoveListObject(&data, r4)
 *     L_end: mov r0, r4; pop
 */
#include <nnsys/fnd.h>

extern char data_0219d07c[];

void *func_0203c13c(void) {
    void *r = NNS_FndGetNextListObject(data_0219d07c, 0);
    if (r != 0) NNS_FndRemoveListObject(data_0219d07c, r);
    return r;
}
