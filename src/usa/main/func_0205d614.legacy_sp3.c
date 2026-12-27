typedef struct {
    char pad[0x428];
    void *field_428;
} T_0205d688;

extern int func_0205d648(T_0205d688 **pp, int val, void **out);
extern int GsHash_DeleteItem(void *self, void *value);

void func_0205d614(T_0205d688 **p, int a1) {
    T_0205d688 *inner = *p;
    void *local;
    if (func_0205d648(p, a1, &local) == 0) {
        return;
    }
    GsHash_DeleteItem(inner->field_428, local);
}
