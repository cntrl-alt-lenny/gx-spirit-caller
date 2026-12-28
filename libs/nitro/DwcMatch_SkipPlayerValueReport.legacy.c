#include "game/datagrams.h"

/* Does nothing: DwcMatch_InitServerReporting gives it as GsReport.writePlayerValue. */
void DwcMatch_SkipPlayerValueReport(int key, int index, GsReportBuffer *report, void *user) {
}
