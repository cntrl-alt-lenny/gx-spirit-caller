typedef struct {
    unsigned int ip;
    unsigned char address[6];
    unsigned short tick;
} Entry;
extern unsigned int data_0219ee3c;
extern Entry data_0219eeb0[8];
extern unsigned char data_0219eeba[];
extern int func_02073df0(unsigned int ip);
extern int func_02073d6c(unsigned int arg);
extern unsigned long long func_02092fc8(void);
extern void func_02094688(void *src, void *dst, int n);

void func_02073444(void *address, unsigned int ip, int create) {
    unsigned short tick;
    unsigned int i;
    unsigned int chosen;
    unsigned short oldest;
    int age;
    unsigned int offset;
    if (ip == 0x7f000001) return;
    if (ip == data_0219ee3c) return;
    if (func_02073df0(ip) == 0) return;
    if (func_02073d6c(ip) != 0) return;
    tick = (unsigned short)(func_02092fc8() >> 16);
    for (i = 0; i < 8; i++) {
        if (data_0219eeb0[i].ip == ip) {
            *(unsigned short *)(data_0219eeba + i * 12) = tick;
            func_02094688(address, data_0219eeb0[i].address, 6);
            return;
        }
    }
    if (create == 0) return;
    oldest = 0;
    chosen = 0;
    for (i = 0; i < 8; i++) {
        if (data_0219eeb0[i].ip == 0) {
            chosen = i;
            break;
        }
        age = tick - data_0219eeb0[i].tick;
        if ((short)age > oldest) {
            chosen = i;
            oldest = age;
        }
    }
    offset = chosen * 12;
    *(unsigned int *)((unsigned char *)data_0219eeb0 + offset) = ip;
    func_02094688(address, (unsigned char *)data_0219eeb0 + offset + 4, 6);
    *(unsigned short *)(data_0219eeba + offset) = tick;
}


