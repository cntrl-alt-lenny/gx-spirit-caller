#include "../game/datagrams.h"

extern char gGsReportFinalQueryIdText[];        /* "final\\\\queryid\\1.1" */

/* Writes the keys and values of this console as one text, \key\value\..., without a final zero in
 * the length. What does not fit the buffer is cut off. */
void GsReport_BuildTextReply(GsReport *report, GsReportBuffer *buffer) {
    buffer->len = 1;
    buffer->data[0] = '\\';
    GsReport_AppendTextFields(report, buffer, REPORT_SERVER_KEYS);
    GsReport_AppendTextFields(report, buffer, REPORT_PLAYER_KEYS);
    GsReport_AppendTextFields(report, buffer, REPORT_TEAM_KEYS);
    GsReport_AppendString(buffer, gGsReportFinalQueryIdText);
    buffer->len -= 1;
}
