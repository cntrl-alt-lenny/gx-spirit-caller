struct Transfer {
    int src;
    int dst;
};

extern struct Transfer data_ov004_02293c20;
extern void func_ov004_021f7148(void);
extern int func_ov004_02200b60(int a, int b, int c, unsigned char d);

int func_ov004_021f7178(int a, int b, int c) {
    data_ov004_02293c20.src = a + (b << 5);
    data_ov004_02293c20.dst = (c << 5) + 0x5000000;
    return func_ov004_02200b60(1, (int)func_ov004_021f7148, 0, 0x78);
}
