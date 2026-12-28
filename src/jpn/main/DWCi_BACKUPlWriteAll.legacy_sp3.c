/* DWCi_BACKUPlWriteAll: write the four pages of the Wi-Fi settings to the backup memory, each until
 * it reads back right. Return 1 if DwcBackup_FinishWrite agrees at the end. */
#include "../game/dwc_session.h"
#include "game/types.h"
#include <nitro/math_crc.h>

extern u32 gDwcBackupWifiAddress;       /* address of the first page in the backup memory */

extern void DwcBackup_WriteBytes(u32 destination, u32 length, void *address);
extern int verify(void *expected, u32 source, u32 length, void *scratch);
extern int DwcBackup_FinishWrite(void);

int DWCi_BACKUPlWriteAll(DwcSettingsWork *work) {
    DwcSettingsPage *pages = work->pages;
    int i;
    u32 destination = gDwcBackupWifiAddress;
    DwcSettingsPage *page = work->pages;

    for (i = 0; i < DWC_SETTINGS_PAGES; i++) {
        int crc = MATH_CalcCRC16(work->crcTable, page, DWC_PAGE_CRC_SIZE);

        pages[i].crc = crc;
        do {
            DwcBackup_WriteBytes(destination, sizeof(*page), page);
        } while (verify(page, destination, sizeof(*page), work->check) == 0);
        page++;
        destination += sizeof(*page);
    }
    return DwcBackup_FinishWrite() != 0;
}
