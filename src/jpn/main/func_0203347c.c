typedef struct {
    char   _pad[0xe78];
    void  *handle;
    int    handle_a;
    int    handle_b;
    char   _pad2[0x38];
    void (*callback)(void *h, int a, int b);
} obj_020334cc_t;

extern void *func_02045274(int *a, int *b);

void *Wifi_CaptureError(obj_020334cc_t *o) {
    int a;
    int b;
    void *h;

    if (o->handle != 0) {
        return o->handle;
    }
    h = func_02045274(&a, &b);
    if (h == 0) {
        return 0;
    }
    o->handle = h;
    o->handle_a = a;
    o->handle_b = b;
    if (o->callback != 0) {
        o->callback(h, a, b);
    }
    return h;
}
