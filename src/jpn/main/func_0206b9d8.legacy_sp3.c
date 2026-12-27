typedef struct {
    unsigned char pad[0x498];
    char *key;
    int ascending;
} SortContext;
extern SortContext *data_0219ebf4;
extern int GsServer_GetIntField(void *self, char *name, int fallback);

int func_0206b9d8(void *a, void *b) {
    int result;
    a = *(void **)a;
    void *second = *(void **)b;
    result = GsServer_GetIntField(a, data_0219ebf4->key, 0);
    result -= GsServer_GetIntField(second, data_0219ebf4->key, 0);
    if (data_0219ebf4->ascending == 0)
        result = -result;
    return result;
}

