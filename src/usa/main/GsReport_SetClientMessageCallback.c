#include "../game/datagrams.h"

/* Sets the function that gets the messages of other consoles. */
void GsReport_SetClientMessageCallback(GsReport *report, GsReportMessageCallback callback) {
    if (report == 0) {
        report = gGsReportDefault;
    }
    report->received = callback;
}
