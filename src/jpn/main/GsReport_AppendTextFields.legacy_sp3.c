#include "../game/gs_report_data.h"
#include "../game/gs_key_names.h"
#include "../game/network_text.h"

#include <runtime/stdio.h>
#include "../game/datagrams.h"

/* Appends every key of one kind and its value as key\value\. */
void GsReport_AppendTextFields(GsReport *report, GsReportBuffer *buffer, int kind) {
    int count, i, j, old;
    char text[0x80];
    GsReportKeyList list;
    char *name;

    list.count = 0;
    if ((unsigned)(kind - 1) > 1) {
        count = 1;
    } else {
        count = report->getCount(kind, report->user);
    }
    report->listKeys(kind, &list, report->user);
    for (i = 0; i < list.count; i++) {
        name = gGsKeyNames[list.keys[i]];
        if (!name) {
            name = gGsReportUnknownName;
        }
        if (kind == REPORT_SERVER_KEYS) {
            GsReport_AppendString(buffer, name);
            buffer->data[buffer->len - 1] = '\\';
            old = buffer->len;
            report->writeServerValue(list.keys[i], buffer, report->user);
            if (old == buffer->len) {
                GsReport_AppendString(buffer, gGsReportEmptyValue);
            }
            buffer->data[buffer->len - 1] = '\\';
        } else {
            for (j = 0; j < count; j++) {
                sprintf(text, gGsReportIndexedKeyFormat, name, j);
                GsReport_AppendString(buffer, text);
                buffer->data[buffer->len - 1] = '\\';
                old = buffer->len;
                if (kind == REPORT_PLAYER_KEYS) {
                    report->writePlayerValue(list.keys[i], j, buffer, report->user);
                } else if (kind == REPORT_TEAM_KEYS) {
                    report->writeTeamValue(list.keys[i], j, buffer, report->user);
                }
                if (old == buffer->len) {
                    GsReport_AppendString(buffer, gGsReportEmptyValue);
                }
                buffer->data[buffer->len - 1] = '\\';
            }
        }
    }
}
