typedef struct {
    unsigned char pad[0x498];
    char *key;
    int ascending;
} SortContext;
extern SortContext *gGsServerListBeingSorted;
struct GsServer;
extern int GsServer_GetIntField(struct GsServer *server, const unsigned char *name, int fallback);

int GsServerList_CompareIntFields(void *a, void *b) {
    int result;
    a = *(void **)a;
    void *second = *(void **)b;
    result = GsServer_GetIntField(a, (unsigned char *)gGsServerListBeingSorted->key, 0);
    result -= GsServer_GetIntField(second, (unsigned char *)gGsServerListBeingSorted->key, 0);
    if (gGsServerListBeingSorted->ascending == 0)
        result = -result;
    return result;
}

