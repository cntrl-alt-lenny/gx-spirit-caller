#include "game/card_service.h"
#include "game/hw_registers.h"

extern void MIi_CardDmaCopy32(unsigned int dmaNo, unsigned int src, unsigned int dest,
    unsigned int size);

/* The read command splits the ROM address across two words. */
void CARDi_SetCardDma(void) {
    CardService *const service = &gCartridgeState;

    MIi_CardDmaCopy32(service->dma, REG_ADDR_CARD_DATA, service->dest, sizeof(gCardRomReader.cache));
    CARDi_SetRomOp((service->source >> 8) | 0xb7000000, service->source << 24);
    REG_ROMCTRL = gCardRomReader.ctrl;
}
