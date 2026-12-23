typedef struct {
    unsigned long long a;
    unsigned long long b;
    int valid;
} Ids;

extern int func_02044e9c(Ids *ids);
extern int func_020444d8(Ids *ids, void *arg);

int func_02044e58(void *arg) {
    Ids ids;
    if (func_02044e9c(&ids) == 0) {
        return 0;
    }
    return func_020444d8(&ids, arg) != 0;
}
