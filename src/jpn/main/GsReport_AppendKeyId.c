#include "../game/datagrams.h"

/* Adds a key to the list; one out of range, or that has no room, is left out. */
void GsReport_AppendKeyId(GsReportKeyList *list, int key) {
    int count = list->count;

    if (count >= REPORT_MAX_KEYS) {
        return;
    }
    if (key < 1 || key > REPORT_MAX_KEYS) {
        return;
    }
    list->count = count + 1;
    list->keys[count] = key;
}
