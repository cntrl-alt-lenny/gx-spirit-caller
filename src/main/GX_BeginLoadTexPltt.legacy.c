extern unsigned short gGxTexPlttStartAddrs[];
extern int gGxTexPlttLoadBank;
extern int gGxTexPlttLoadAddress;
extern int Vram_ResetTexturePaletteBanks(void);

void GX_BeginLoadTexPltt(void) {
    int result = Vram_ResetTexturePaletteBanks();
    int idx = result >> 4;

    gGxTexPlttLoadBank = result;
    gGxTexPlttLoadAddress = gGxTexPlttStartAddrs[idx] << 12;
}
