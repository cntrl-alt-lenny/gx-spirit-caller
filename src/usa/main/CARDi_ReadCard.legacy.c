#include "../game/card_service.h"
extern void CARDi_SetRomOp(unsigned int cmd, unsigned int arg);
extern int CARDi_ReadFromCache(CardRomReader *request);

void CARDi_ReadCard(CardRomReader *req) {
    CardService *const c = &gCartridgeState;
    unsigned int *rctrl = (unsigned int *)0x040001a4;
    unsigned int *rdata = (unsigned int *)0x04100010;
    unsigned int *dst;
    unsigned int *buf = req->cache.words;

    for (;;) {
        unsigned int addr = c->source & ~0x1ff;
        unsigned int i;
        unsigned int status;

        if (addr != c->source || (((unsigned int)(dst = (unsigned int *)c->dest) & 3) != 0) || c->remaining < 0x200) {
            dst = buf;
            req->cachedAddress = addr;
        }
        CARDi_SetRomOp((addr >> 8) | 0xb7000000, addr << 24);
        i = 0;
        *(volatile unsigned int *)rctrl = req->ctrl;
        do {
            status = *(volatile unsigned int *)rctrl;
            if (status & 0x800000) {
                unsigned int word = *(volatile unsigned int *)rdata;

                if (i < 0x200) {
                    dst[i] = word;
                    i++;
                }
            }
        } while (status & 0x80000000);
        if (dst == (unsigned int *)c->dest) {
            gCartridgeState.source += 0x200;
            gCartridgeState.dest += 0x200;
            gCartridgeState.remaining -= 0x200;
            if (gCartridgeState.remaining == 0) {
                return;
            }
        } else if (CARDi_ReadFromCache(req) == 0) {
            return;
        }
    }
}
