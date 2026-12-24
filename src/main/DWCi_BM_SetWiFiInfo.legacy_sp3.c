#include <nitro/math_crc.h>

typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef struct { u32 a, b; u32 lo, hi; u16 flags; u8 tail[2]; } State;
/* A saved page ends with its owner and a checksum; the buffer goes on with the
 * page read back for comparison and the checksum table. */
typedef struct { u8 data[0xf0]; u8 owner[14]; u16 crc; u8 check[0x100]; u16 table[0x100]; } Page;

extern int data_0219da78;
extern u8 data_0219da7c[];
extern u8 *DWCi_BACKUPlConvWifiInfo(State *p);
extern int func_02043b70(void);
extern int verify(void *a0, int a1, int a2, void *a3);
extern void func_02043c28(int a0, int a1, void *a2);
extern int func_02043ca4(u32 a, u32 size, void *address);
extern void func_02093bfc(void);
extern void func_02094688(const void *src, void *dst, u32 n);
extern void MATHi_CRC16InitTableRev(unsigned short *table, unsigned int polynomial);

int DWCi_BM_SetWiFiInfo(State *arg, Page *page) {
    int i;
    int address = data_0219da78;

    DWCi_BACKUPlConvWifiInfo(arg);
    MATHi_CRC16InitTableRev(page->table, 0xa001);
    i = 0;
    do {
        if (func_02043ca4(address, 0x100, page) == 0) {
            func_02093bfc();
            return 0;
        }
        func_02094688(data_0219da7c, page->owner, 14);
        page->crc = MATH_CalcCRC16(page->table, page, 0xfe);
        do {
            func_02043c28(address, 0x100, page);
        } while (verify(page, address, 0x100, page->check) == 0);
        address += 0x100;
        i++;
    } while (i < 2);
    return func_02043b70() != 0;
}
