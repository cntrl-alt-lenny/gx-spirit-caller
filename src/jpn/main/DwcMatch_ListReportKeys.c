#include "../game/datagrams.h"

extern unsigned char gDwcMatchKeys[];

/* A GsReportKeysCallback: lists the keys of the server entry, the fixed ones and those that the
 * game has added to gDwcMatchKeys (154 entries of 12 bytes). Players and teams have none. */
void DwcMatch_ListReportKeys(int kind, GsReportKeyList *keys, void *user) {
    switch (kind) {
    case REPORT_SERVER_KEYS: {
        unsigned char *p;
        int i;

        GsReport_AppendKeyId(keys, 0x8);
        GsReport_AppendKeyId(keys, 0xa);
        GsReport_AppendKeyId(keys, 0x32);
        GsReport_AppendKeyId(keys, 0x33);
        GsReport_AppendKeyId(keys, 0x34);
        GsReport_AppendKeyId(keys, 0x35);
        GsReport_AppendKeyId(keys, 0x36);

        p = gDwcMatchKeys;
        for (i = 0; i < 0x9a; i++) {
            if (*p != 0) {
                GsReport_AppendKeyId(keys, *p);
            }
            p += 0xc;
        }
        return;
    }
    case REPORT_PLAYER_KEYS:
        return;
    case REPORT_TEAM_KEYS:
        return;
    }
}
