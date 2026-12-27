/* Match the key against byte 1 of the data returned for each non-null entry. */

extern unsigned char *func_02062424(void *entry);
extern void *gDwcControl;      /* global pointer; only tested for NULL */
extern void *data_0219da14[];

void *func_0204681c(int key) {
    int i;
    if (gDwcControl == 0) return 0;
    for (i = 0; i < 0x20; i++) {
        void *e = data_0219da14[i];
        if (e != 0) {
            if (key == (int)func_02062424(e)[1]) return data_0219da14[i];
        }
    }
    return 0;
}
