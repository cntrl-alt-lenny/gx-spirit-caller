/* Sound_FlushCommandsAndWait: sends the waiting sound commands and waits until they are done. The same code as
 * EraseSync. */
#include "../game/sound_load.h"
#include <nitro/snd.h>

void Sound_FlushCommandsAndWait(void) {
    int tag = SND_GetCurrentCommandTag();
    SND_FlushCommand(1);
    SND_WaitForCommandProc(tag);
}
