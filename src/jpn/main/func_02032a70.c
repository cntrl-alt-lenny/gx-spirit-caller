typedef struct {
    char          _pad[0xeac];
    unsigned int  flags;
    char          _pad2[0x30];
    void        (*callback)(int b);
} obj_02032ac4_t;

extern int Wifi_CaptureError(obj_02032ac4_t *o);
extern void func_02032790(obj_02032ac4_t *o);

void func_02032a70(int a, int b, obj_02032ac4_t *o) {
    if (Wifi_CaptureError(o) != 0) {
        return;
    }
    o->flags |= 0x1000;
    if (b == 0) {
        o->flags |= 0x2000;
        func_02032790(o);
    } else {
        o->flags &= ~0x2000;
    }
    if (o->callback != 0) {
        o->callback(b);
    }
}
