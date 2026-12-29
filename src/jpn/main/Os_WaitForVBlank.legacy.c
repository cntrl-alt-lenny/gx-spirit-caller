/* Os_WaitForVBlank: spin a short delay, then kick OS_WaitIrq(1,1). STYLE-A
 * epilogue (legacy mwcc 1.2/sp2p3). */
#include "../game/cartridge_slot.h"
#include "../game/irq_control.h"
#include "../game/scene2d.h"

void Os_WaitForVBlank(void){
    WaitByLoop(1);
    OS_WaitIrq(1, 1);
}
