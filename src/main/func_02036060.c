/* func_02036060: sends the waiting sound commands and waits until they are done. The same code as
 * EraseSync. */
#include <nitro/snd.h>

void func_02036060(void) {
    int tag = SND_GetCurrentCommandTag();
    SND_FlushCommand(1);
    SND_WaitForCommandProc(tag);
}
