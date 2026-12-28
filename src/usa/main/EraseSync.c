/* EraseSync: sends the waiting sound commands and waits until they are done. The same code as
 * Sound_FlushCommandsAndWait. */
#include <nitro/snd.h>

void EraseSync(void) {
    int tag = SND_GetCurrentCommandTag();
    SND_FlushCommand(1);
    SND_WaitForCommandProc(tag);
}
