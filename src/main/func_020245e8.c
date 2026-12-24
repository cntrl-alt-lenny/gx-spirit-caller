/* func_020245e8: null-guard on *p; then test bit 2 of the u16 flags
 * at p+0x16a. bit set -> func_02025a10(p), else func_020264f0(p);
 * then clear *p, return 1. (h<<29)>>31 isolates bit 2, matching
 * the SysWork_IsGameCleared single-bit extract idiom; the +0x100/+0x6a
 * address split is forced (0x16a exceeds the ldrh imm range). */
extern int func_02025a10(void *p);
extern int func_020264f0(void *p);

int func_020245e8(void *p) {
    unsigned short h;
    if (*(int *)p == 0) return 0;
    h = *(unsigned short *)((char *)p + 0x16a);
    if ((unsigned)(h << 29) >> 31) {
        func_02025a10(p);
    } else {
        func_020264f0(p);
    }
    *(int *)p = 0;
    return 1;
}
