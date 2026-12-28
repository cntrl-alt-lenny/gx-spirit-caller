typedef struct {
    char pad0[0xde8];
    int unkde8;
} Session;

extern void Dwc_InitDefaultConnection(int *p);
extern void Dwc_SelectAuthServer(int n);
extern void Dwc_StartConnection(void);

int Wifi_StartConnection(Session *self, int flag) {
    Dwc_InitDefaultConnection(&self->unkde8);
    if (flag != 0) {
        Dwc_SelectAuthServer(2);
    }
    Dwc_StartConnection();
    return 0;
}
