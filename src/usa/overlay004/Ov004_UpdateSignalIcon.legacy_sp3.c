#include "ov004_wifi.h"
#include <nitro/wm_state.h>

#define SKIP_SIGNAL_READ 0x8000   /* Keep level zero for this channel result. */

extern int WM_GetLinkLevel(void);

static inline u16 DisableIrq(void) {
    u16 prev = REG_IME;

    REG_IME = 0;
    return prev;
}

static inline u16 RestoreIrq(u16 enable) {
    u16 prev = REG_IME;

    REG_IME = enable;
    return prev;
}

/* Task: draws the signal's strength, 0 to 3. */
void Ov004_UpdateSignalIcon(UiTask *task, void *arg) {
    int level = 0;
    u16 irq = DisableIrq();

    if (WM_GetAllowedChannel() != SKIP_SIGNAL_READ) {
        level = WM_GetLinkLevel();
    }
    RestoreIrq(irq);

    Ov004_CopyCell(UI_BOTTOM, gOv004_SignalIconCells[gOv004_SignalIcon->type][level],
                   gOv004_SignalIcon->oam);
    UiOam_SetPosition(gOv004_SignalIcon->oam, gOv004_SignalIconPosition.x,
                      gOv004_SignalIconPosition.y);
    UiOam_SetPriority(gOv004_SignalIcon->oam, 2);
}
