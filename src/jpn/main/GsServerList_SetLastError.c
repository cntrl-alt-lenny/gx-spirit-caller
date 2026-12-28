#include "../game/server_browser.h"

/* Sets the text of the last error. */
void GsServerList_SetLastError(GsServerList *list, char *lastError) {
    list->lastError = lastError;
}
