typedef struct {
    char pad[0x16];
    unsigned short h_16;
} state_021a8d2c_h16_t;

extern state_021a8d2c_h16_t *gWmSystemWork;
extern int WmInitCore(unsigned char *memory, unsigned int dma, unsigned int size);

int WM_Init(int work, int a1) {
    int result = WmInitCore((unsigned char *)work, a1, 0xf00);
    if (result == 0) {
        gWmSystemWork->h_16 = 0;
    }
    return result;
}
