#include <nitro/os_time.h>

#include "../game/dwc_match.h"

extern void *Dwc_AllocateMemory(int kind, int size);

/* What the caller gives for option 0; the rest of a DwcMatchTimeout is set here. */
typedef struct {
    unsigned char isEnabled;
    unsigned char minPlayers;
    unsigned short unk2;
    unsigned int timeout;       /* 0x4: in ms */
} DwcTimeoutSetting;            /* 8 bytes */

/* Sets a matching option. 0: `value` is a DwcTimeoutSetting. 1: `value` points to an int, the
 * isEnabled of DwcMatchOnce. Returns 0 on success. */
int DwcMatch_SetMatchOption(int option, void *value, int unused) {
    DwcTimeoutSetting *setting = value;

    if (DWC_MATCH == 0) return 1;
    if (setting == 0) return 3;
    switch (option) {
    case 0:
        if (DWC_MATCH->state == DWC_STATE_POLL_TIMEOUT) return 1;
        if (setting->isEnabled != 0 && setting->minPlayers <= 1) return 3;
        if (gDwcMatchTimer == 0) {
            gDwcMatchTimer = Dwc_AllocateMemory(4, sizeof(DwcMatchTimeout));
            if (gDwcMatchTimer == 0) return 4;
        }
        gDwcMatchTimer->isEnabled = setting->isEnabled;
        gDwcMatchTimer->minPlayers = setting->minPlayers;
        gDwcMatchTimer->pollCount = 0;
        gDwcMatchTimer->pad03 = 0;
        gDwcMatchTimer->timeout = setting->timeout;
        gDwcMatchTimer->repliedMask = 0;
        gDwcMatchTimer->expiredMask = 0;
        gDwcMatchTimer->startTick = OS_GetTick();
        gDwcMatchTimer->pollTick = OS_GetTick();
        return 0;
    case 1:
        if (*(int *)value != 0) {
            gDwcMatchOnce.isEnabled = 1;
        } else {
            gDwcMatchOnce.isEnabled = 0;
        }
        gDwcMatchOnce.isDone = 0;
        return 0;
    default:
        return 2;
    }
}
