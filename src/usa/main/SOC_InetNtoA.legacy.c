extern char data_0219ec94[];
typedef struct { int addr; } InAddr;
extern char *SOC_InetNtoP(int a, void *b, void *c, int d);

void *SOC_InetNtoA(InAddr a0) {
    SOC_InetNtoP(2, &a0, data_0219ec94, 0x10);
    return data_0219ec94;
}
