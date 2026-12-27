typedef struct {
    char pad[0xeb4];
    unsigned int field_eb4;
} Obj0203361c;

extern int Wifi_CaptureError(Obj0203361c *);
extern void func_02032d70(Obj0203361c *);
extern void Dwc_UpdateSession(void);

void func_0203361c(Obj0203361c *arg0) {
    if ((arg0->field_eb4 & 1) == 0) {
        return;
    }
    if (Wifi_CaptureError(arg0) == 0) {
        func_02032d70(arg0);
    }
    Dwc_UpdateSession();
    Wifi_CaptureError(arg0);
}
