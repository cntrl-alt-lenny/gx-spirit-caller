/* DwcData_ClearWorkPointer: zero-out leaf — *(int *)gDwcDataWork = 0.
 *
 *     ldr r0, .L_02052394
 *     mov r1, #0x0
 *     str r1, [r0, #0x0]
 *     bx  lr
 *  .L_02052394: .word gDwcDataWork
 */

#include "game/dwc_data.h"

extern char gDwcDataWork[];

void DwcData_ClearWorkPointer(void) {
    *(int *)gDwcDataWork = 0;
}
