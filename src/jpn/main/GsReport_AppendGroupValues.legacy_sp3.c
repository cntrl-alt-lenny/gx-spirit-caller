#include "../game/gs_report_data.h"
#include "../game/gs_key_names.h"
#include "../game/network_text.h"

#include "runtime/intrinsics.h"
#include "../game/datagrams.h"

/* Appends the values of `len` keys. For players and teams their number comes first. With a `len` of
 * 255 the game lists the keys, and their names are appended too. */
void GsReport_AppendGroupValues(GsReport *report, GsReportBuffer *buffer, int kind, int len,
                                unsigned char *keys) {
    GsReportKeyList list;
    unsigned short val;
    int count;
    int i, j, k, old;

    list.count = 0;
    if (len == 0) {
        return;
    }
    if ((unsigned int)(kind - 1) <= 1) {
        if (sizeof(buffer->data) - buffer->len < sizeof(val)) {
            return;
        }
        count = report->getCount(kind, report->user);
        val = (((unsigned short)count >> 8) & 0xff) | (((unsigned short)count << 8) & 0xff00);
        __memcpy(buffer->data + buffer->len, &val, 2);
        buffer->len += 2;
    } else {
        count = 1;
    }
    if (len == 0xff) {
        report->listKeys(kind, &list, report->user);
        for (k = 0; k < list.count; k++) {
            char *name = gGsKeyNames[list.keys[k]];
            GsReport_AppendString(buffer, name == 0 ? gGsReportUnknownName : name);
            if (kind == REPORT_SERVER_KEYS) {
                old = buffer->len;
                report->writeServerValue(list.keys[k], buffer, report->user);
                if (old == buffer->len) {
                    GsReport_AppendString(buffer, gGsReportEmptyValue);
                }
            }
        }
        if (REPORT_BUFFER_SIZE - buffer->len < 1) {
            return;
        }
        buffer->data[buffer->len++] = 0;
        len = list.count;
        keys = list.keys;
        if (kind == REPORT_SERVER_KEYS) {
            return;
        }
    }
    for (i = 0; i < count; i++) {
        for (j = 0; j < len; j++) {
            old = buffer->len;
            if (kind == REPORT_SERVER_KEYS) {
                report->writeServerValue(keys[j], buffer, report->user);
            } else if (kind == REPORT_PLAYER_KEYS) {
                report->writePlayerValue(keys[j], i, buffer, report->user);
            } else if (kind == REPORT_TEAM_KEYS) {
                report->writeTeamValue(keys[j], i, buffer, report->user);
            }
            if (old == buffer->len) {
                GsReport_AppendString(buffer, gGsReportEmptyValue);
            }
        }
    }
}
