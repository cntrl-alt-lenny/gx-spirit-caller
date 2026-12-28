#include <nitro/os_irq.h>

extern void DC_WaitWriteBufferEmpty(void);
extern unsigned int OS_GetDTCMAddress(void);
extern void IC_InvalidateRange(unsigned int addr, unsigned int len);
extern void DC_StoreRange(unsigned int addr, unsigned int len);
extern void DC_InvalidateRange(unsigned int addr, unsigned int len);
typedef void (*IrqCallback)(int);
extern void CARDi_SetCardDma(void);
extern void CARDi_OnReadCard(void);
extern char File_ReadRomLocked[];

#include "../game/card_service.h"

typedef struct {
    char pad[0x60];
    unsigned int w60;
} Hw;

extern Hw *gCardRomHeader;


int CARDi_TryReadCardDma(CardRomReader *out) {
    CardService *const d = &gCartridgeState;
    unsigned int addr = d->dest;
    unsigned int len = d->remaining;
    int ok = 0;
    int aligned = 0;
    int dmaSafe = 0;
    int dmaValid = 0;
    unsigned int off = addr & 0x1f;

    if (off == 0 && (unsigned int)d->dma <= 3) {
        dmaValid = 1;
    }
    if (dmaValid) {
        unsigned int cur = OS_GetDTCMAddress();
        int overlaps = 1;
        unsigned int inITCM = 0;
        unsigned int end = addr + len;
        if (end > (unsigned int)File_ReadRomLocked && addr < 0x2000000) {
            inITCM = 1;
        }
        if (inITCM == 0 && (cur >= end || cur + 0x4000 <= addr)) {
            overlaps = 0;
        }
        if (!overlaps) {
            dmaSafe = 1;
        }
    }
    if (dmaSafe) {
        if (((d->source | len) & 0x1ff) == 0) {
            aligned = 1;
        }
    }
    if (aligned) {
        if (len != 0) {
            ok = 1;
        }
    }
    out->ctrl = (gCardRomHeader->w60 & ~0x7000000) | 0xa1000000;
    if (ok) {
        int irq = OS_DisableIrq();
        IC_InvalidateRange(addr, len);
        if (off != 0) {
            addr -= off;
            DC_StoreRange(addr, 0x20);
            DC_StoreRange(addr + len, 0x20);
            len += 0x20;
        }
        DC_InvalidateRange(addr, len);
        DC_WaitWriteBufferEmpty();
        OS_SetIrqFunction(0x80000, (IrqCallback)CARDi_OnReadCard);
        OS_ResetRequestIrqMask(0x80000);
        OS_EnableIrqMask(0x80000);
        OS_RestoreIrq(irq);
        CARDi_SetCardDma();
    }
    return ok;
}
