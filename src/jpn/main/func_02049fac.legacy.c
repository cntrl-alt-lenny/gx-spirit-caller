/* Does nothing: DwcMatch_InitServerReporting takes its address. The name is the address, so each region has its
 * own file. */
#include "../game/datagrams.h"

void DwcMatch_SkipPlayerValueReport(int key, int index, GsReportBuffer *report, void *user) {
}
