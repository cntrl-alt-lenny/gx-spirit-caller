#include "../game/datagrams.h"

/* Sets the function that hears of this console's public address. */
void GsReport_SetAddressCallback(GsReport *report, GsReportAddressCallback callback) {
    if (report == 0) {
        report = gGsReportDefault;
    }
    report->addressFound = callback;
}
