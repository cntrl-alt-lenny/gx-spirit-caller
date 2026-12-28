#include "../game/wifi_session.h"

/* Wifi_GetDuplicateFriendMap: null-guarded pointer offset. Returns
 * Wifi_GetLinkTask()'s result + 0x448, or 0 if null. The +0x448
 * is split into +0x48 + +0x400 because 0x448 doesn't fit in an
 * 8-bit rotated immediate; mwcc emits two predicated `addne`s.
 *
 *     stmdb sp!, {r3, lr}
 *     bl    Wifi_GetLinkTask
 *     cmp   r0, #0x0
 *     moveq r0, #0x0
 *     addne r0, r0, #0x48
 *     addne r0, r0, #0x400
 *     ldmia sp!, {r3, pc}
 */

extern LinkTask *Wifi_GetLinkTask(void);

unsigned char *Wifi_GetDuplicateFriendMap(void) {
    LinkTask *r = Wifi_GetLinkTask();
    if (r == 0) return 0;
    return r->sameFriend;
}
