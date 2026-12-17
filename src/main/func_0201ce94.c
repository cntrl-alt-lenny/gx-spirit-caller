typedef struct {
    int f0;
    unsigned int f4;
    int f8;
    int fc;
    int f10;
} State0218febc;
typedef struct {
    unsigned short raw[8];
} Packet;
typedef struct {
    unsigned short sizes[32];
} SizeQueue;
extern State0218febc data_0218febc;
extern int data_020c5db0;
extern SizeQueue data_0218ff4c;
extern Packet data_0219000c[32];
extern Packet data_02191e20;
extern char data_0218fef4[];

extern int func_0201cfa0(void);
extern void func_0201c99c(void);
/* forwards r0-r2 untouched to func_020202ac, which takes three arguments */
extern int func_02020b78();
extern void func_020927b8(char *self);
extern void func_02092748(char *self);
extern void func_02094688(const void *src, void *dst, unsigned int size);

void func_0201ce94(void)
{
    if (func_0201cfa0() != 0 && data_0218febc.f10 != 0 && data_020c5db0 != 0) {
        Packet *packet = data_0219000c;
        data_020c5db0 = 0;
        packet += data_0218febc.f4;
        func_02094688(packet, &data_02191e20, data_0218ff4c.sizes[data_0218febc.f4]);
        func_02020b78(&data_02191e20, data_0218ff4c.sizes[data_0218febc.f4], func_0201c99c);
        func_020927b8(data_0218fef4);
        data_0218febc.f4 = (data_0218febc.f4 + 1) & 31;
        data_0218febc.f10--;
        func_02092748(data_0218fef4);
    }
}
