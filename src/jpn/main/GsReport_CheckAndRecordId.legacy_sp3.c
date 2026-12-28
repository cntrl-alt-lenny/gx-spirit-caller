#include "../game/datagrams.h"

/* 1 if the number of a client message is among the last ten, else 0 and it is stored. */
int GsReport_CheckAndRecordId(GsReport *report, int id) {
    int i;

    for (i = 0; i < 10; i++) {
        if (id == report->recentIds[i]) {
            return 1;
        }
    }
    report->recentIndex = (report->recentIndex + 1) % 10;
    report->recentIds[report->recentIndex] = id;
    return 0;
}
