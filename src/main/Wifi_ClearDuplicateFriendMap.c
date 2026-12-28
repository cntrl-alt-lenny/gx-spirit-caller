#include "game/wifi_session.h"

/* Wifi_ClearDuplicateFriendMap: C-42 — helper-check (returns ptr) + memset-helper at +0x448.
 *
 *   push {r3, lr}
 *   bl Wifi_GetLinkTask()
 *   cmp r0, #0; popeq
 *   add r0, r0, #0x48; add r0, r0, #0x400      ; ptr + 0x448 (split immediate)
 *   mov r1, #0; mov r2, #0x3c
 *   bl MI_CpuFill8(p+0x448, 0, 0x3c)
 *   pop
 */

#include <nitro/mi.h>

extern LinkTask *Wifi_GetLinkTask(void);

void Wifi_ClearDuplicateFriendMap(void) {
    LinkTask *p = Wifi_GetLinkTask();
    if (p == 0) return;
    MI_CpuFill8(p->sameFriend, 0, sizeof(p->sameFriend));
}
