/* func_ov012_021caf44: return the first active entry in the data_ov012_021cc80c
 * table (stride 0x14), as told by func_ov000_021ac7a8. Only one slot is scanned;
 * returns 0 when it is inactive. (ov012_core.h) */
extern int func_ov000_021ac7a8(void *);
extern struct {
    char pad0[0x130];
    int button[5];
} data_ov012_021cc6dc;

void *func_ov012_021caf44(void) {
    char *p = (char *)data_ov012_021cc6dc.button;
    int i;
    for (i = 0; i < 1; i++) {
        if (func_ov000_021ac7a8(p))
            return p;
        p += 0x14;
    }
    return 0;
}
