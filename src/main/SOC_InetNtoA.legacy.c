extern char data_0219ed74[];

typedef struct {
    int addr;
} InAddr;

extern char *SOC_InetNtoP(int family, void *src, void *buf, int len);

void *SOC_InetNtoA(InAddr address) {
    SOC_InetNtoP(2, &address, data_0219ed74, 0x10);
    return data_0219ed74;
}
