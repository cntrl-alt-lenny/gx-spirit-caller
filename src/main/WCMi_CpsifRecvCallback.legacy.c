typedef void (*Fn)(void *, void *, void *, unsigned short);

typedef struct {
    unsigned char pad[0x28];
    Fn callback;
} Data_021a0890;

extern Data_021a0890 gWcmCpsifWork;

void WCMi_CpsifRecvCallback(char *payload) {
    Fn fn = gWcmCpsifWork.callback;

    if (fn == 0) {
        return;
    }
    fn(payload + 0x1e, payload + 0x18, payload + 0x2c, *(unsigned short *)(payload + 0x6));
}
