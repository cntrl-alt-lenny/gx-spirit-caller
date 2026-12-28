#include <nitro/os_format.h>

extern char gDwcMatchPidKey[];
extern char gDwcMatchTypeKey[];
extern char gDwcMatchReservationKey[];
extern char data_020ff8d8[];
extern char gDwcMatchSearchFilterFormat[];

int DwcMatch_FormatSearchFilter(char *buf, int pid, int players, int type) {
    return OS_SNPrintf((signed char *)buf, 0x100, (const signed char *)gDwcMatchSearchFilterFormat,
                data_020ff8d8, 3, gDwcMatchPidKey, pid, players, players,
                gDwcMatchTypeKey, type, gDwcMatchReservationKey, gDwcMatchPidKey);
}
