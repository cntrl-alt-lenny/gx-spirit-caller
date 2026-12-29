#include "ov004_wifi.h"

extern u32 gDtcmStart[];     /* the fast memory; the interrupts to report are near its end */

/* The interrupt handler: runs the tasks that write to the screen, and tells the system that it has
 * run. */
void Ov004_HandleVBlank(void) {
    Ov004_RunTasks(UI_TASKS_VBLANK);
    *(u32 *)((char *)gDtcmStart + 0x3ff8) |= IRQ_VBLANK;
}
