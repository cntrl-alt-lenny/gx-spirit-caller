typedef struct {
    unsigned int offset;
    unsigned int length;
} RomRegion;

extern unsigned int data_021a8320;
extern int data_021a831c;
extern RomRegion data_021a8324;
extern RomRegion data_021a832c;
extern char data_021a8334[];
extern char data_021024b8[];
extern int func_02090868(void);
extern void func_0209cae4(void);
extern void func_02097810(void *arc);
extern int func_02097700(void *arc, const char *name, int len);
extern void func_02097238(void *arc, int (*proc)(void *archive, int command), unsigned int flags);
extern int func_020975f0(void *arc, unsigned int base, unsigned int fat, unsigned int fatSize, unsigned int fnt, unsigned int fntSize, void (*read)(), void (*write)());
extern int func_02098618(void *archive, int command);
extern void func_02098620();
extern int func_02098628(void *archive, int command);
extern void func_020986b8();
extern void func_020986c0();

static inline const RomRegion *getRomRegionFNT(void) {
    return (const RomRegion *)0x027ffe40;
}

static inline const RomRegion *getRomRegionFAT(void) {
    return (const RomRegion *)0x027ffe48;
}

void func_02098478(unsigned int dmaNo) {
    data_021a8320 = dmaNo;
    data_021a831c = func_02090868();
    data_021a8324.offset = 0;
    data_021a8324.length = 0;
    data_021a832c.offset = 0;
    data_021a832c.length = 0;
    func_0209cae4();
    func_02097810(data_021a8334);
    func_02097700(data_021a8334, data_021024b8, 3);
    if (*(unsigned short *)0x027ffc40 == 2) {
        data_021a8324.offset = 0xffffffff;
        data_021a8324.length = 0;
        data_021a832c.offset = 0xffffffff;
        data_021a832c.length = 0;
        func_02097238(data_021a8334, func_02098618, 0xffffffff);
        func_020975f0(data_021a8334, 0, 0, 0, 0, 0, func_02098620, func_020986b8);
    } else {
        const RomRegion *const fnt = getRomRegionFNT();
        const RomRegion *const fat = getRomRegionFAT();
        func_02097238(data_021a8334, func_02098628, 0x602);
        if (fnt->offset != 0xffffffff && fnt->offset != 0 && fat->offset != 0xffffffff && fat->offset != 0) {
            func_020975f0(data_021a8334, 0, fat->offset, fat->length, fnt->offset, fnt->length, func_020986c0, func_020986b8);
        }
    }
}
