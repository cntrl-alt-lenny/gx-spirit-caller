#include "../game/gs_report_data.h"
#include <runtime/stdio.h>
#include "../game/datagrams.h"

/* Appends a number as a text. */
void GsReport_AppendInt(GsReportBuffer *buffer, int value) {
    char local[24];
    sprintf(local, gGsReportIntFormat, value);
    GsReport_AppendString(buffer, local);
}
