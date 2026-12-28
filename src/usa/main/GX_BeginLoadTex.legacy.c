/* Where textures go for each set of texture banks, in units of 0x1000: up to two blocks. */
typedef struct {
    unsigned short firstAddr;
    unsigned short secondAddr;     /* 0 when there is one block */
    unsigned short firstBlockSize;
} TextureBankLoad;

extern const TextureBankLoad gGxTextureBankLoadTable[];
extern int gGxLoadTexBanks;
extern int gGxLoadTexFirstAddr;
extern int gGxLoadTexSecondAddress;
extern int gGxTexFirstBlockSize;
extern int Vram_ResetTextureBanks(void);

/* Takes the texture banks to the processor, so that GX_LoadTex can write to them. */
void GX_BeginLoadTex(void) {
    int banks = Vram_ResetTextureBanks();
    int firstAddr = gGxTextureBankLoadTable[banks].firstAddr;
    int secondAddr = gGxTextureBankLoadTable[banks].secondAddr;
    int firstBlockSize = gGxTextureBankLoadTable[banks].firstBlockSize;

    gGxLoadTexBanks = banks;
    gGxLoadTexFirstAddr = firstAddr << 12;
    gGxLoadTexSecondAddress = secondAddr << 12;
    gGxTexFirstBlockSize = firstBlockSize << 12;
}
