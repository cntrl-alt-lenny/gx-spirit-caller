#include "../game/gx_banks.h"
#include "../game/vram_reset.h"
#include "../game/texture_load.h"
#include "../game/gx_tex_pltt.h"

void GX_BeginLoadTexPltt(void) {
    int result = Vram_ResetTexturePaletteBanks();
    int idx = result >> 4;

    gGxTexPlttLoadBank = result;
    gGxTexPlttLoadAddress = (unsigned char *)(gGxTexPlttStartAddrs[idx] << 12);
}
