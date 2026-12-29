#include "../game/wcm_state.h"
#include "../game/wireless_scan.h"
#include <nitro/os_irq.h>
#include "../game/library_objects.h"

/* The default channels, with the bit that sets them. */
#define DEFAULT_CHANNELS (WCM_OPTION_SET_CHANNELS | 1 << 13 | 1 << 7 | 1 << 1)

/* Adds the bits of `flags` to the option, after clearing each part whose SET bit is among them.
 * Returns the old option. */
unsigned int WCM_UpdateOption(unsigned int flags) {
    int irq = OS_DisableIrq();
    WcmWork *work = gWcmWork;
    unsigned int replaced = 0;
    unsigned int old = work->option;    /* the original reads this before the NULL check */

    if (!work) {
        OS_RestoreIrq(irq);
        return 0;
    }
    if (flags & WCM_OPTION_SET_CHANNELS) {
        replaced |= WCM_OPTION_CHANNELS;
        if (!(flags & WCM_OPTION_CHANNELS)) {
            flags |= DEFAULT_CHANNELS;
        }
    }
    if (flags & WCM_OPTION_SET_UNK10000) {
        replaced |= WCM_OPTION_UNK10000;
    }
    if (flags & WCM_OPTION_SET_UNK40000) {
        replaced |= WCM_OPTION_UNK40000;
    }
    if (flags & WCM_OPTION_SET_UNK100000) {
        replaced |= WCM_OPTION_UNK100000;
    }
    if (flags & WCM_OPTION_SET_SCAN_ROUNDS) {
        replaced |= WCM_OPTION_SCAN_ROUNDS;
    }
    work->option = flags | (old & ~replaced);
    OS_RestoreIrq(irq);
    return old;
}
