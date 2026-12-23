typedef struct {
    unsigned int offset;
    unsigned int length;
} RomRegion;

extern unsigned int data_021a8240;
extern int data_021a823c;
extern RomRegion data_021a8244;
extern RomRegion data_021a824c;
extern char data_021a8254[];
extern char data_021023d8[];
extern int func_02090780(void);
extern void func_0209c9f0(void);
extern void func_0209771c(void *arc);
extern int func_0209760c(void *arc, const char *name, int len);
extern void func_02097144(void *arc, int (*proc)(void *archive, int command), unsigned int flags);
extern int func_020974fc(void *arc, unsigned int base, unsigned int fat, unsigned int fatSize, unsigned int fnt, unsigned int fntSize, void (*read)(), void (*write)());
extern int func_02098524(void *archive, int command);
extern void func_0209852c();
extern int func_02098534(void *archive, int command);
extern void func_020985c4();
extern void func_020985cc();

static inline const RomRegion *getRomRegionFNT(void) {
    return (const RomRegion *)0x027ffe40;
}

static inline const RomRegion *getRomRegionFAT(void) {
    return (const RomRegion *)0x027ffe48;
}

void func_02098478(unsigned int dmaNo) {
    data_021a8240 = dmaNo;
    data_021a823c = func_02090780();
    data_021a8244.offset = 0;
    data_021a8244.length = 0;
    data_021a824c.offset = 0;
    data_021a824c.length = 0;
    func_0209c9f0();
    func_0209771c(data_021a8254);
    func_0209760c(data_021a8254, data_021023d8, 3);
    if (*(unsigned short *)0x027ffc40 == 2) {
        data_021a8244.offset = 0xffffffff;
        data_021a8244.length = 0;
        data_021a824c.offset = 0xffffffff;
        data_021a824c.length = 0;
        func_02097144(data_021a8254, func_02098524, 0xffffffff);
        func_020974fc(data_021a8254, 0, 0, 0, 0, 0, func_0209852c, func_020985c4);
    } else {
        const RomRegion *const fnt = getRomRegionFNT();
        const RomRegion *const fat = getRomRegionFAT();
        func_02097144(data_021a8254, func_02098534, 0x602);
        if (fnt->offset != 0xffffffff && fnt->offset != 0 && fat->offset != 0xffffffff && fat->offset != 0) {
            func_020974fc(data_021a8254, 0, fat->offset, fat->length, fnt->offset, fnt->length, func_020985cc, func_020985c4);
        }
    }
}
