#include "../game/scene.h"
#include <nitro/os_irq.h>
#include "../game/scene2d.h"

void Main_SetTransferPoll(int value) {
    volatile unsigned int *interruptEnable = (volatile unsigned int *)0x04000210;

    OS_SetIrqMask(*interruptEnable & ~1u);
    gSharedState.poll = (SceneStep)value;
    OS_SetIrqMask(*interruptEnable | 1u);
}
