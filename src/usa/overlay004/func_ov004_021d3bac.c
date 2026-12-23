extern char data_02105a90[];
extern char data_ov004_0220b2a0[];
extern char data_ov004_02291388[];

extern int func_02033048(void *a, unsigned int b);
extern char *func_0202c06c(int id);
extern void func_ov004_021d86ac(void *a, char *b, int c);
extern void func_0200886c(void);
extern int func_02007214(void);
extern void func_ov004_021d8be4(void *a);
extern void *func_02032638(void);
extern int func_02032e38(void *self, void *a1);
extern int func_02032ea8(void *self, int idx, void *ptr);

/* func_ov004_021d3bac: init hook -- if 02033048's region-check (against
 * the "AYXJ" game-code constant) passes, allocate + register a resource
 * (021d86ac) and, unless 02007214's late-fail gate trips, hand it to
 * 021d8be4. Either way it then re-registers the current context (via the
 * 02032638 singleton) at data_02105a90, and finally re-registers 60 more
 * sub-slots walking data_ov004_0220b2a0+0x128+0x3c00 in 0x54-byte strides.
 */
int func_ov004_021d3bac(int unused0) {
    char *base = data_ov004_0220b2a0;

    if (func_02033048(data_02105a90, 0x4159584a) == 1) {
        void *h = func_0202c06c(0xe8);
        func_ov004_021d86ac(data_ov004_02291388, h, 1);
        func_0200886c();
        if (func_02007214() != 0) {
            return -1;
        }
        func_ov004_021d8be4(data_ov004_02291388);
    }

    func_02032e38(func_02032638(), data_02105a90);

    {
        int i;
        char *p = base + 0x128 + 0x3c00;
        for (i = 0; i < 0x3c; i++) {
            func_02032ea8(func_02032638(), i, p);
            p += 0x54;
        }
    }
    return 0;
}
