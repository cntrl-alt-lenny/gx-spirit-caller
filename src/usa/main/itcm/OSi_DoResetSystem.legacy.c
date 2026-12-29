/* Restart the console: wait until the other processor has confirmed the reset, load the program
 * again from the card, and jump to the restart code. */

/* volatile because OSi_CommonCallback sets it while the loop below waits: OS_InitReset registers that
 * callback for messages of the other processor, which arrive by interrupt. */
#include "../../game/system_start.h"

extern volatile unsigned short gOsiResetReady;
extern void OSi_DoBoot(void);

void OSi_DoResetSystem(void) {
    while (!gOsiResetReady) {}
    *(volatile unsigned short *)0x04000208 = 0;
    OSi_ReloadRomData();
    OSi_DoBoot();
}
