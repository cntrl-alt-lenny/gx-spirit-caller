/* func_02024594: null-guard on *p; then test bit 2 of the u16 flags
 * at p+0x16a. bit set -> func_020259bc(p), else func_0202649c(p);
 * then clear *p, return 1. (h<<29)>>31 isolates bit 2, matching
 * the SysWork_IsGameCleared single-bit extract idiom; the +0x100/+0x6a
 * address split is forced (0x16a exceeds the ldrh imm range). */
extern int func_020259bc(void *p);
extern int func_0202649c(void *p);

int func_02024594(void *p) {
    unsigned short h;
    if (*(int *)p == 0) return 0;
    h = *(unsigned short *)((char *)p + 0x16a);
    if ((unsigned)(h << 29) >> 31) {
        func_020259bc(p);
    } else {
        func_0202649c(p);
    }
    *(int *)p = 0;
    return 1;
}
