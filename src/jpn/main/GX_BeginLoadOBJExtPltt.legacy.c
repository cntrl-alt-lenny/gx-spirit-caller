#include "../game/gx_banks.h"
#include "../game/vram_reset.h"

void GX_BeginLoadOBJExtPltt(void) {
    int r = Vram_ResetObjExtPaletteBanks();
    gGxObjExtPlttBank = r;
    switch (r) {
    case 0:
        return;
    case 0x40:
        gObjExtPlttAddress = 0x06894000;
        return;
    case 0x20:
        gObjExtPlttAddress = 0x06890000;
        return;
    }
}
