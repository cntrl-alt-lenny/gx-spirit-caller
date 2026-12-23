typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef struct { u32 a, b; u32 lo, hi; u16 flags; u8 tail[2]; } State;
/* A saved page ends with its owner and a checksum; the buffer goes on with the
 * page read back for comparison and the checksum table. */
typedef struct { u8 data[0xf0]; u8 owner[14]; u16 crc; u8 check[0x100]; u16 table[0x100]; } Page;

extern int data_0219d998;
extern u8 data_0219d99c[];
extern u8 *func_02043a28(State *p);
extern int func_02043b20(void);
extern int func_02043b8c(void *a0, int a1, int a2, void *a3);
extern int func_02043bd8(int a0, int a1, void *a2);
extern int func_02043c54(u32 a, u32 size, void *address);
extern void func_02093b08(void);
extern void func_02094688(const void *src, void *dst, u32 n);
extern int func_020a662c(void *a, void *b, int c);
extern void func_020a6764(unsigned short *table, unsigned int polynomial);

int func_020444d8(State *arg, Page *page) {
    int i;
    int address = data_0219d998;

    func_02043a28(arg);
    func_020a6764(page->table, 0xa001);
    i = 0;
    do {
        if (func_02043c54(address, 0x100, page) == 0) {
            func_02093b08();
            return 0;
        }
        func_02094688(data_0219d99c, page->owner, 14);
        page->crc = func_020a662c(page->table, page, 0xfe);
        do {
            func_02043bd8(address, 0x100, page);
        } while (func_02043b8c(page, address, 0x100, page->check) == 0);
        address += 0x100;
        i++;
    } while (i < 2);
    return func_02043b20() != 0;
}
