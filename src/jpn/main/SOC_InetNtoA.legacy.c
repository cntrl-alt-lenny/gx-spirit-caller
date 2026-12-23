extern char data_0219ec94[];
extern void SOC_InetNtoP(int a, void *b, void *c, int d);

void *SOC_InetNtoA(int a0, int a1, int a2, int a3) {
    SOC_InetNtoP(2, &a0, data_0219ec94, 0x10);
    return data_0219ec94;
}
