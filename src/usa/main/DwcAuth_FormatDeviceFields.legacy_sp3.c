#include <nitro/mi.h>
#include <nitro/os_cache.h>
#include <nitro/os_format.h>
#include <nitro/os_irq.h>
#include <nitro/rtc.h>
#include "../game/dwc_http.h"

/* The game code and the maker code in the copy of the cartridge's header. */
#define ROM_GAME_CODE ((u8 *)0x027ffe0c)
#define ROM_MAKER_CODE ((u8 *)0x027ffe10)

/* What OS_GetOwnerInfo writes, as far as this file reads it. */
typedef struct OwnerInfo {
    u8 language; /* 0x00 */
    u8 unk1;
    u8 birth[2];      /* 0x02 */
    u16 nickname[10]; /* 0x04 */
    u8 unk18[0x3c];
} OwnerInfo; /* 0x54 */

extern char gDwcAuthUserIdFormat[]; /* "%013llu" */
extern char gDwcAuthPasswordFormat[]; /* "%03u" */
extern char gDwcAuthLanguageFormat[]; /* "%02x" */
extern char gDwcAuthBirthdayFormat[]; /* "%02x%02x" */
extern char gDwcAuthDeviceTimeFormat[]; /* "%02d" six times: year to second */
extern char gDwcAuthApInfoFormat[]; /* "%02d:0000000-00" */

extern void func_02094688(const void *src, void *dst, int size); /* copies bytes */
extern void OS_GetMacAddress(u8 *mac);                              /* the console's MAC address */
extern void OS_GetOwnerInfo(OwnerInfo *out);
extern void OS_HaltForever(void); /* stops for good */
extern u8 *WCM_GetApMacAddress(void);
extern u8 *WCM_GetApEssid(u16 *length);
extern int DwcAp_GetSelectedKind(void);
extern void DwcAp_CopyShapPayload(void *essid, void *out);

/* Writes the device's fields of a login request as texts. Returns 0 when the clock or the access
 * point cannot be read. */
int DwcAuth_FormatDeviceFields(DwcAuthDeviceFields *out, DwcWifiInfo *info) {
    OwnerInfo owner;
    int date[4];
    int time[3];
    u8 mac[6];
    u16 essidLength;
    int irqState;
    u8 *bssid;
    u8 *essid;
    int i;
    u8 *src;
    char *dst;

    MI_CpuFill8(out, 0, sizeof(*out));
    if (info->userId != 0) {
        OS_SNPrintf(out->userid, sizeof(out->userid), gDwcAuthUserIdFormat, info->userId);
    } else {
        OS_SNPrintf(out->userid, sizeof(out->userid), gDwcAuthUserIdFormat, info->tempUserId);
    }
    OS_SNPrintf(out->passwd, sizeof(out->passwd), gDwcAuthPasswordFormat, info->passwd);
    if (*ROM_GAME_CODE == 0) {
        OS_HaltForever();
    }
    func_02094688(ROM_GAME_CODE, out->gamecd, sizeof(out->gamecd) - 1);
    if (*ROM_MAKER_CODE == 0) {
        OS_HaltForever();
    }
    func_02094688(ROM_MAKER_CODE, out->makercd, sizeof(out->makercd) - 1);
    out->unitcd[0] = '0';
    OS_GetMacAddress(mac);
    src = mac;
    dst = out->macadr;
    for (i = 0; i < 6; i++) {
        OS_SPrintf(dst, gDwcAuthLanguageFormat, *src);
        src++;
        dst += 2;
    }
    OS_GetOwnerInfo(&owner);
    if (owner.language > 6) {
        owner.language = 1;
    }
    OS_SNPrintf(out->lang, sizeof(out->lang), gDwcAuthLanguageFormat, owner.language);
    func_02094688(owner.nickname, out->devname, sizeof(owner.nickname));
    OS_SNPrintf(out->birth, sizeof(out->birth), gDwcAuthBirthdayFormat, owner.birth[0], owner.birth[1]);
    if (RTC_GetDate(date) != 0 || RTC_GetTime(time) != 0) {
        return 0;
    }
    OS_SNPrintf(out->devtime, sizeof(out->devtime), gDwcAuthDeviceTimeFormat, date[0], date[1], date[2],
                time[0], time[1], time[2]);
    irqState = OS_DisableIrq();
    bssid = WCM_GetApMacAddress();
    DC_InvalidateRange(bssid, 6);
    if (bssid == 0) {
        OS_RestoreIrq(irqState);
        return 0;
    }
    dst = out->bssid;
    for (i = 0; i < 6; i++) {
        OS_SPrintf(dst, gDwcAuthLanguageFormat, bssid[i]);
        dst += 2;
    }
    OS_SNPrintf(out->apinfo, sizeof(out->apinfo), gDwcAuthApInfoFormat, DwcAp_GetSelectedKind());
    essid = WCM_GetApEssid(&essidLength);
    DC_InvalidateRange(essid, 0x20);
    if (essid == 0) {
        OS_RestoreIrq(irqState);
        return 0;
    }
    /* If the network's name carries data marked "NDWCSHAP", ten bytes of it replace the
     * "0000000-00" after the kind. */
    DwcAp_CopyShapPayload(essid, out->apinfo + 3);
    func_02094688(essid, out->ssid, sizeof(out->ssid) - 1);
    OS_RestoreIrq(irqState);
    return 1;
}
