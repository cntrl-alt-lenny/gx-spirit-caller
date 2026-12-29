#include "../game/card_service.h"
extern void MI_CpuCopyBytes(void *dst, u32 src, u32 len);

int CARDi_ReadFromCache(CardRomReader *request) {
    CardService *g = &gCartridgeState;
    u32 masked = g->source & ~0x1FFu;

    if (masked == request->cachedAddress) {
        u32 rem = g->source - masked;
        u32 chunk = 0x200 - rem;

        if (chunk > g->remaining) {
            chunk = g->remaining;
        }
        MI_CpuCopyBytes(request->cache.bytes + rem, g->dest, chunk);
        g->source += chunk;
        g->dest += chunk;
        g->remaining -= chunk;
    }
    return g->remaining != 0;
}
