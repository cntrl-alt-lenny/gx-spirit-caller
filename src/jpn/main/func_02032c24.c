typedef struct {
    char          _pad[0xeac];
    unsigned int  flags;
    char          _pad2[0x48];
    void        (*callback)(int b);
} obj_02032c78_t;

extern int Wifi_CaptureError(obj_02032c78_t *o);

void func_02032c24(int a, int b, obj_02032c78_t *o) {
    o->flags &= ~0x200;
    if (Wifi_CaptureError(o) != 0) {
        return;
    }
    if (b != 0) {
        o->flags |= 0x100;
    }
    if (o->callback != 0) {
        o->callback(b);
    }
}
