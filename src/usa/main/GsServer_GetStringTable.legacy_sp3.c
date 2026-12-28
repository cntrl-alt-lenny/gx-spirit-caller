#include "../game/server_browser.h"

extern HashTable *gGsServer_StringTable;

/* The table of all shared texts, made at the first call. The list is not used. */
HashTable *GsServer_GetStringTable(GsServerList *list) {
    if (gGsServer_StringTable == 0) {
        gGsServer_StringTable = GsHash_CreateTable(sizeof(GsSharedString), 0x64, 2,
                                                   GsServer_HashSharedString,
                                                   GsServer_CompareSharedStrings,
                                                   GsServer_FreeSharedString);
    }
    return gGsServer_StringTable;
}
