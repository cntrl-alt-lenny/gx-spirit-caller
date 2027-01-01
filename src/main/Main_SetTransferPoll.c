#include "game/scene.h"
#include <nitro/os_irq.h>
#include "game/hw_registers.h"
#include "game/scene2d.h"

void Main_SetTransferPoll(int value) {
    volatile unsigned int *interruptEnable = &REG_IE;

    OS_SetIrqMask(*interruptEnable & ~1u);
    gSharedState.poll = (SceneStep)value;
    OS_SetIrqMask(*interruptEnable | 1u);
}
