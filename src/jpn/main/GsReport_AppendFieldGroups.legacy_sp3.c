#include "../game/datagrams.h"

void GsReport_AppendFieldGroups(GsReport *report, GsReportBuffer *buffer, int serverCount,
                                unsigned char *serverKeys, int playerCount,
                                unsigned char *playerKeys, int teamCount, unsigned char *teamKeys) {
    GsReport_AppendGroupValues(report, buffer, REPORT_SERVER_KEYS, serverCount, serverKeys);
    GsReport_AppendGroupValues(report, buffer, REPORT_PLAYER_KEYS, playerCount, playerKeys);
    GsReport_AppendGroupValues(report, buffer, REPORT_TEAM_KEYS, teamCount, teamKeys);
}
