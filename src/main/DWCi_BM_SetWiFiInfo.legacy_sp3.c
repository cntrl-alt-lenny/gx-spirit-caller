#include <nitro/math_crc.h>

typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef struct {
    u32 a, b;
    u32 lo, hi;
    u16 flags;
    u8 tail[2];
} State;
/* A saved page ends with its owner and a checksum; the buffer goes on with the
 * page read back for comparison and the checksum table. */
typedef struct {
    u8 data[0xf0];
    u8 owner[14];
    u16 crc;
    u8 check[0x100];
    u16 table[0x100];
} Page;

extern u32 gDwcBackupWifiAddress;
extern u8 gDwcBackupWifiInfo[];
extern u8 *DWCi_BACKUPlConvWifiInfo(State *p);
extern int DwcBackup_FinishWrite(void);
extern int verify(void *expected, u32 source, u32 length, void *scratch);
extern void DwcBackup_WriteBytes(u32 destination, u32 length, void *address);
extern int DwcBackup_ReadBytes(u32 source, u32 size, void *address);
extern void OS_HaltForever(void);
extern void func_02094688(const void *src, void *dst, u32 n);
extern void MATHi_CRC16InitTableRev(unsigned short *table, unsigned int polynomial);

int DWCi_BM_SetWiFiInfo(State *arg, Page *page) {
    int i;
    u32 address = gDwcBackupWifiAddress;

    DWCi_BACKUPlConvWifiInfo(arg);
    MATHi_CRC16InitTableRev(page->table, 0xa001);
    i = 0;
    do {
        if (DwcBackup_ReadBytes(address, 0x100, page) == 0) {
            OS_HaltForever();
            return 0;
        }
        func_02094688(gDwcBackupWifiInfo, page->owner, 14);
        page->crc = MATH_CalcCRC16(page->table, page, 0xfe);
        do {
            DwcBackup_WriteBytes(address, 0x100, page);
        } while (verify(page, address, 0x100, page->check) == 0);
        address += 0x100;
        i++;
    } while (i < 2);
    return DwcBackup_FinishWrite() != 0;
}
