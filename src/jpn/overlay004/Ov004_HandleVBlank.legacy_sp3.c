#include "../game/irq_callback.h"
#include "ov004_wifi.h"

/* The interrupt handler: runs the tasks that write to the screen, and tells the system that it has
 * run. */
void Ov004_HandleVBlank(void) {
    Ov004_RunTasks(UI_TASKS_VBLANK);
    IRQ_CHECK_FLAGS |= IRQ_VBLANK;
}
