typedef struct {
    char pad[0x16];
    unsigned short h_16;
} state_021a8d2c_h16_t;

extern state_021a8d2c_h16_t *data_021a8d2c;
extern int WmInitCore(int a0, int a1, int flags);

int WM_Init(int a0, int a1) {
    int result = WmInitCore(a0, a1, 0xf00);
    if (result == 0) {
        data_021a8d2c->h_16 = 0;
    }
    return result;
}
