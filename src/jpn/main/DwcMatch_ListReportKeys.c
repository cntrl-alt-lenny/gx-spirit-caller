#include "../game/dwc_search.h"
#include "../game/datagrams.h"

#include "../game/dwc_match_keys.h"

/* A GsReportKeysCallback: lists the keys of the server entry, the fixed ones and those that the
 * game has added to gDwcMatchKeys. Players and teams have none. */
void DwcMatch_ListReportKeys(int kind, GsReportKeyList *keys, void *user) {
    switch (kind) {
    case REPORT_SERVER_KEYS: {
        DwcMatchKey *p;
        int i;

        GsReport_AppendKeyId(keys, 0x8);
        GsReport_AppendKeyId(keys, 0xa);
        GsReport_AppendKeyId(keys, 0x32);
        GsReport_AppendKeyId(keys, 0x33);
        GsReport_AppendKeyId(keys, 0x34);
        GsReport_AppendKeyId(keys, 0x35);
        GsReport_AppendKeyId(keys, 0x36);

        p = gDwcMatchKeys;
        for (i = 0; i < DWC_KEY_COUNT; i++) {
            if (p->id != 0) {
                GsReport_AppendKeyId(keys, p->id);
            }
            p++;
        }
        return;
    }
    case REPORT_PLAYER_KEYS:
        return;
    case REPORT_TEAM_KEYS:
        return;
    }
}
