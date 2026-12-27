typedef struct {
    char pad[0xeac];
    unsigned int field_eb4;
} Obj0203361c;

extern int Wifi_CaptureError(Obj0203361c *);
extern void func_02032d1c(Obj0203361c *);
extern void Dwc_UpdateSession(void);

void func_020335cc(Obj0203361c *arg0) {
    if ((arg0->field_eb4 & 1) == 0) {
        return;
    }
    if (Wifi_CaptureError(arg0) == 0) {
        func_02032d1c(arg0);
    }
    Dwc_UpdateSession();
    Wifi_CaptureError(arg0);
}
