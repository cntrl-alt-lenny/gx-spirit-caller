/* Sound_TakeFreeStreamRequest: helper1 + cond helper2 + return helper1_ret.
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

extern char gSoundFreeStreamRequests[];

void *Sound_TakeFreeStreamRequest(void) {
    void *r = NNS_FndGetNextListObject(gSoundFreeStreamRequests, 0);
    if (r != 0) NNS_FndRemoveListObject(gSoundFreeStreamRequests, r);
    return r;
}
