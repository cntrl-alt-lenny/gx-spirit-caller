#include "../game/digest_tables.h"
#include "../game/dwc_backup.h"
#include "../game/pxi_callbacks.h"
#include "../game/dwc_backup_wifi.h"
#include <nitro/math_crc.h>

typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
#include "../game/dwc_session.h"
/* A saved page ends with its owner and a checksum; the buffer goes on with the
 * page read back for comparison and the checksum table. */
typedef struct DwcBackupPage {
    u8 data[0xf0];
    u8 owner[14];
    u16 crc;
    u8 check[0x100];
    u16 table[0x100];
} DwcBackupPage;

extern u32 gDwcBackupWifiAddress;
extern int verify(void *expected, u32 source, u32 length, void *scratch);
extern void OS_HaltForever(void);
extern void MI_CpuCopyBytes(const void *src, void *dst, u32 n);

int DWCi_BM_SetWiFiInfo(DwcConsoleId *arg, DwcBackupPage *page) {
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
        MI_CpuCopyBytes(gDwcBackupWifiInfo, page->owner, 14);
        page->crc = MATH_CalcCRC16(page->table, page, 0xfe);
        do {
            DwcBackup_WriteBytes(address, 0x100, page);
        } while (verify(page, address, 0x100, page->check) == 0);
        address += 0x100;
        i++;
    } while (i < 2);
    return DwcBackup_FinishWrite() != 0;
}
