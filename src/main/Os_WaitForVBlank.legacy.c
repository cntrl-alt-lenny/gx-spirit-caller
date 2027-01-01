/* Waits a moment, then for the next vertical blank (interrupt 1). */
#include "game/cartridge_slot.h"
#include "game/irq_control.h"
#include "game/scene2d.h"

void Os_WaitForVBlank(void){
    WaitByLoop(1);
    OS_WaitIrq(1, 1);
}
