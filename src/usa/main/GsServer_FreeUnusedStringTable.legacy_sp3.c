struct HashTable;
extern struct HashTable *gGsServer_StringTable;
extern int GsHash_CountItems(struct HashTable *p);
extern void GsHash_FreeTable(struct HashTable *table);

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
