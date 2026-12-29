#include "../game/display_load.h"
#include "../game/vram_reset.h"

extern int gGX_LoadBgExtPlttBank;
extern int gGxBgExtPlttLoadAddress;
extern int gGxBgExtPlttStartOffset;

void GX_BeginLoadBGExtPltt(void) {
    int r = Vram_ResetBgExtPaletteBanks();
    gGX_LoadBgExtPlttBank = r;
    switch (r) {
    case 0:
        return;
    case 0x10:
        gGxBgExtPlttLoadAddress = 0x06880000;
        gGxBgExtPlttStartOffset = 0;
        return;
    case 0x40:
        gGxBgExtPlttLoadAddress = 0x06894000;
        gGxBgExtPlttStartOffset = 0x4000;
        return;
    case 0x20:
    case 0x60:
        gGxBgExtPlttLoadAddress = 0x06890000;
        gGxBgExtPlttStartOffset = 0;
        return;
    }
}
