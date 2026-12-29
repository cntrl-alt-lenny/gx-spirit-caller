/* DWC_BM_Init: read the console's Wi-Fi settings, check their four pages and repair what is broken.
 * The first two pages keep copies of the owner and of the mask of used connections, so that one of
 * them can restore the other. */
#include "../game/dwc_session.h"
#include <nitro/math_crc.h>
#include <nitro/mi.h>

enum {
    SETTINGS_OK = 0,
    SETTINGS_NOT_WRITTEN = -10000,
    SETTINGS_NOT_READ = -10001,
    SETTINGS_CONNECTION_LOST = -10002,  /* a used connection was broken and is empty now */
    SETTINGS_RESET = -10003             /* all is new, though the last two pages were still good */
};
#define CRC16_POLYNOMIAL 0xa001

extern void DWCi_BACKUPlSetWiFi(const unsigned char *owner);
extern int DWCi_BACKUPlWriteAll(DwcSettingsWork *work);
extern int DWCi_BACKUPlRead(void *work);
extern int DWCi_BACKUPlInit(unsigned short *work);
extern void initPage(DwcSettingsPage *pages, int index);
extern int init(DwcSettingsPage *pages);
extern int DWC_BM_CheckApRecord(DwcSettingsPage *page);
extern void MATHi_CRC16InitTableRev(unsigned short *table, unsigned int polynomial);

int DWC_BM_Init(DwcSettingsWork *work) {
    int isValid[DWC_SETTINGS_PAGES];
    int i;
    int isConnectionLost;
    DwcSettingsPage *page;
    DwcSettingsPage *checkedPage;
    int crc;

    MI_CpuFill8(work, 0, sizeof(*work));
    if (DWCi_BACKUPlInit((unsigned short *)work) == 0) {
        return SETTINGS_NOT_READ;
    }
    MATHi_CRC16InitTableRev(work->crcTable, CRC16_POLYNOMIAL);
    if (DWCi_BACKUPlRead(work) == 0) {
        return SETTINGS_NOT_READ;
    }
    MI_CpuFill8(isValid, 0, sizeof(isValid));
    page = work->pages;
    checkedPage = work->pages;
    for (i = 0; i < DWC_CONNECTION_PAGES; i++) {
        crc = MATH_CalcCRC16(work->crcTable, page, DWC_PAGE_CRC_SIZE);
        if (crc == work->pages[i].crc && DWC_BM_CheckApRecord(checkedPage) != 0) {
            isValid[i] = 1;
        }
        page++;
        checkedPage++;
    }
    crc = MATH_CalcCRC16(work->crcTable, &work->pages[3], DWC_PAGE_CRC_SIZE);
    if (crc == work->pages[3].crc) {
        isValid[3] = 1;
    }
    if (isValid[0] && isValid[1] && isValid[2] && isValid[3]) {
        DWCi_BACKUPlSetWiFi(work->pages[0].owner);
        return SETTINGS_OK;
    }
    if (!isValid[0] && !isValid[1] && !isValid[2] && !isValid[3]) {
        init(work->pages);
        if (DWCi_BACKUPlWriteAll(work)) {
            return SETTINGS_OK;
        }
        return SETTINGS_NOT_WRITTEN;
    }
    if (!(isValid[0] && isValid[1]) && !(isValid[2] && isValid[3])) {
        init(work->pages);
        if (DWCi_BACKUPlWriteAll(work)) {
            return SETTINGS_OK;
        }
        return SETTINGS_NOT_WRITTEN;
    }
    if (!isValid[0] && !isValid[1]) {
        init(work->pages);
        if (DWCi_BACKUPlWriteAll(work)) {
            return SETTINGS_RESET;
        }
        return SETTINGS_NOT_WRITTEN;
    }
    if (!isValid[0]) {
        initPage(work->pages, 0);
        MI_CpuCopyBytes(work->pages[1].owner, work->pages[0].owner, sizeof(work->pages[0].owner));
        work->pages[0].active = work->pages[1].active;
    } else if (!isValid[1]) {
        initPage(work->pages, 1);
        MI_CpuCopyBytes(work->pages[0].owner, work->pages[1].owner, sizeof(work->pages[1].owner));
        work->pages[1].active = work->pages[0].active;
    }
    DWCi_BACKUPlSetWiFi(work->pages[0].owner);
    if (!isValid[2]) {
        initPage(work->pages, 2);
    }
    if (!isValid[3]) {
        MIi_CpuClear16(0, &work->pages[3], sizeof(work->pages[3]));
    }
    isConnectionLost = 0;
    for (i = 0; i < DWC_CONNECTION_PAGES; i++) {
        if (!isValid[i] && (work->pages[0].active & (1 << i))) {
            work->pages[0].active &= ~(1 << i);
            isConnectionLost = 1;
            work->pages[1].active = work->pages[0].active;
        }
    }
    if (!DWCi_BACKUPlWriteAll(work)) {
        return SETTINGS_NOT_WRITTEN;
    }
    if (isConnectionLost) {
        return SETTINGS_CONNECTION_LOST;
    }
    return SETTINGS_OK;
}
