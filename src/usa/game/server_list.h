#ifndef GAME_SERVER_LIST_H_
#define GAME_SERVER_LIST_H_

#include "../game/server_browser.h"

/* Request server lists, parse replies and read server fields. */

extern void GsBrowser_FreeBrowser(GsBrowser *browser);
extern void GsBrowser_HandleQueryResult(GsQueryEngine *engine, int event, GsServer *server,
    void *arg);
extern int GsServerList_FindServerIndex(GsServerList *list, GsServer *server);
extern void GsServerList_FreeList(GsServerList *list);
extern int GsServerList_HashName(const signed char *s, unsigned int divisor);
extern void GsServer_FreeUnusedStringTable(int unused0);
extern signed char *GsServer_NextToken(signed char *s, int delim);
extern int GsServer_ShouldStoreKey(char *str);

#endif /* GAME_SERVER_LIST_H_ */
