#include "../game/card_service.h"

extern void MIi_CardDmaCopy32(unsigned int dmaNo, unsigned int src, unsigned int dest,
    unsigned int size);
extern void CARDi_SetRomOp(unsigned int cmd, unsigned int arg);

/* The read command splits the ROM address across two words. */
void CARDi_SetCardDma(void) {
    CardService *const service = &gCartridgeState;

    MIi_CardDmaCopy32(service->dma, 0x04100010, service->dest, sizeof(gCardRomReader.cache));
    CARDi_SetRomOp((service->source >> 8) | 0xb7000000, service->source << 24);
    *(volatile unsigned int *)0x040001a4 = gCardRomReader.ctrl;
}
