#include "../game/buddy_profiles.h"
#include "../game/server_list.h"

struct HashTable;
extern struct HashTable *gGsServer_StringTable;

void GsServer_FreeUnusedStringTable(int unused0) {
    if (gGsServer_StringTable == 0) {
        return;
    }
    if (GsHash_CountItems(gGsServer_StringTable) != 0) {
        return;
    }
    GsHash_FreeTable(gGsServer_StringTable);
    gGsServer_StringTable = 0;
}
