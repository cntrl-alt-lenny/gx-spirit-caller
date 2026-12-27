typedef unsigned int u32;
struct RingBuf0209 {
    char _pad[0x1c];
    u32 pos; /* +0x1c */
    u32 src; /* +0x20 */
    u32 remain; /* +0x24 */
};
extern struct RingBuf0209 gCartridgeState;
extern void func_02094688(void *dst, u32 src, u32 len);

int CARDi_ReadFromCache(char *request) {
    struct RingBuf0209 *g = &gCartridgeState;
    u32 masked = g->pos & ~0x1FFu;

    if (masked == *(u32 *)(request + 8)) {
        u32 rem = g->pos - masked;
        u32 chunk = 0x200 - rem;

        if (chunk > g->remain) {
            chunk = g->remain;
        }
        func_02094688(request + 0x20 + rem, g->src, chunk);
        g->pos += chunk;
        g->src += chunk;
        g->remain -= chunk;
    }
    return g->remain != 0;
}
