typedef struct {
    unsigned char pad[0x498];
    char *key;
    int ascending;
} SortContext;
extern SortContext *data_0219ebf4;
extern int func_020689ac(void *object, char *key, int fallback);

int func_0206b9d8(void *a, void *b) {
    int result;
    a = *(void **)a;
    void *second = *(void **)b;
    result = func_020689ac(a, data_0219ebf4->key, 0);
    result -= func_020689ac(second, data_0219ebf4->key, 0);
    if (data_0219ebf4->ascending == 0)
        result = -result;
    return result;
}

