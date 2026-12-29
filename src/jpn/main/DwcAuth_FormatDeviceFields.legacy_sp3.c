#include "../game/dwc_auth_text.h"
#include "../game/owner_info.h"
#include <nitro/mi.h>
#include <nitro/os_cache.h>
#include <nitro/os_format.h>
#include <nitro/os_irq.h>
#include <nitro/rtc.h>
#include "../game/dwc_http.h"

/* The game code and the maker code in the copy of the cartridge's header. */
#define ROM_GAME_CODE ((u8 *)0x027ffe0c)
#define ROM_MAKER_CODE ((u8 *)0x027ffe10)

extern void MI_CpuCopyBytes(const void *src, void *dst, unsigned int size);
extern void OS_GetMacAddress(u8 *out);
extern void OS_HaltForever(void); /* stops for good */
extern u8 *WCM_GetApMacAddress(void);
extern u8 *WCM_GetApEssid(u16 *length);
extern int DwcAp_GetSelectedKind(void);
extern void DwcAp_CopyShapPayload(void *in, void *out);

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
        OS_SNPrintf(out->userid, sizeof(out->userid), gDwcAuthUserIdFormat, info->newUserId);
    }
    OS_SNPrintf(out->passwd, sizeof(out->passwd), gDwcAuthPasswordFormat, info->passwd);
    if (*ROM_GAME_CODE == 0) {
        OS_HaltForever();
    }
    MI_CpuCopyBytes(ROM_GAME_CODE, out->gamecd, sizeof(out->gamecd) - 1);
    if (*ROM_MAKER_CODE == 0) {
        OS_HaltForever();
    }
    MI_CpuCopyBytes(ROM_MAKER_CODE, out->makercd, sizeof(out->makercd) - 1);
    out->unitcd[0] = '0';
    OS_GetMacAddress(mac);
    src = mac;
    dst = out->macadr;
    for (i = 0; i < 6; i++) {
        OS_SPrintf(dst, gDwcAuthHexByteFormat, *src);
        src++;
        dst += 2;
    }
    OS_GetOwnerInfo(&owner);
    if (owner.language > 6) {
        owner.language = 1;
    }
    OS_SNPrintf(out->lang, sizeof(out->lang), gDwcAuthHexByteFormat, owner.language);
    MI_CpuCopyBytes(owner.nickname, out->devname, sizeof(owner.nickname));
    OS_SNPrintf(out->birth, sizeof(out->birth), gDwcAuthBirthdayFormat,
                owner.birthday[0], owner.birthday[1]);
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
        OS_SPrintf(dst, gDwcAuthHexByteFormat, bssid[i]);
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
    MI_CpuCopyBytes(essid, out->ssid, sizeof(out->ssid) - 1);
    OS_RestoreIrq(irqState);
    return 1;
}
