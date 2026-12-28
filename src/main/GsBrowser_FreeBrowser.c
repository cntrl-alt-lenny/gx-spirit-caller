/* GsBrowser_FreeBrowser: C-42 — 3-helper void thunk with struct offset.
 *
 *   push {r4, lr}; mov r4, r0
 *   add r0, r4, #76; bl GsServerList_FreeList   ; (&self + 76)
 *   mov r0, r4; bl GsQuery_CloseQueries        ; (self)
 *   mov r0, r4; bl GsMem_Free        ; (self)
 *   pop
 */
#include "game/server_browser.h"

extern void GsServerList_FreeList(GsServerList *list);

void GsBrowser_FreeBrowser(GsBrowser *browser) {
    GsServerList_FreeList(&browser->list);
    GsQuery_CloseQueries(&browser->engine);
    GsMem_Free(browser);
}
