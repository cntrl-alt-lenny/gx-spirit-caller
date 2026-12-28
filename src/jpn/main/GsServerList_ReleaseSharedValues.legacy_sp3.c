#include "../game/server_browser.h"

/* Gives the popular values back and forgets them. */
void GsServerList_ReleaseSharedValues(GsServerList *list) {
    int i;

    for (i = 0; i < list->numPopularValues; i++) {
        GsServerList_ReleaseString(list, list->popularValues[i]);
    }
    list->numPopularValues = 0;
}
