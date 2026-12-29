#include "../game/dwc_backup.h"
#include "../game/system_start.h"
#include <nitro/os_time.h>
#include <nitro/rtc.h>

#include "../game/dwc_session.h"

extern void DWCi_BM_GetWiFiInfo(DwcConsoleId *id);
extern void OS_GetMacAddress(unsigned char *out);
extern unsigned long long DwcAuth_BuildPackedWifiValue(unsigned int a, unsigned int b,
    unsigned int c, unsigned int d);

int DWCi_AUTH_GetNewWiFiInfo(DwcConsoleId *id) {
    int date[4];
    int time[4];
    unsigned char mac[8];
    long long seconds;
    int seed;
    unsigned int multiplier;
    unsigned int addend;
    int macSuffix;
    unsigned char macPrefixDiffers;

    DWCi_BM_GetWiFiInfo(id);
    RTC_Init();
    if (RTC_GetDate(date) != 0) {
        return 0;
    }
    if (RTC_GetTime(time) != 0) {
        return 0;
    }
    seconds = RTC_ConvertDateTimeToSecond(date, time);
    if (seconds < 0) {
        return 0;
    }
    if (Os_IsTickInitialised() != 0) {
        /* The original adds the address of OS_GetTick. */
        seconds += (unsigned int)OS_GetTick;
    }
    multiplier = 0x5d588b65;
    addend = 0x269ec3;
    OS_GetMacAddress(mac);
    seed = (unsigned int)seconds;
    macPrefixDiffers = ((mac[0] << 16) | (mac[1] << 8) | mac[2]) != 0x9bf;
    macSuffix = (mac[3] << 16) | (mac[4] << 8) | mac[5];
    seed = seed * multiplier + addend;
    id->passwd = (((unsigned int)seed >> 16) * 1000) >> 16;
    id->userId = 0;
    if (id->userIdSeed == 0) {
        id->newUserId = 0;
        while (id->newUserId == 0) {
            seed = seed * multiplier + addend;
            while (seed == 0) {
                seed = seed * multiplier + addend;
            }
            id->userIdSeed = seed;
            id->newUserId = DwcAuth_BuildPackedWifiValue(id->userIdSeed,
                    macSuffix, macPrefixDiffers, 0);
        }
    } else {
        id->newUserId = 0;
        while (id->newUserId == 0) {
            id->userIdSeed++;
            id->newUserId = DwcAuth_BuildPackedWifiValue(id->userIdSeed,
                    macSuffix, macPrefixDiffers, 0);
        }
    }
    return 1;
}
