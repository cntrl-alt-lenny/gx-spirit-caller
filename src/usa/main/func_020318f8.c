typedef struct {
    unsigned int field_0;
    unsigned int counter;
} state_0203194c_t;

extern state_0203194c_t data_0219acd8;
extern void func_02093b08(void);

unsigned long long func_020318f8(unsigned int x) {
    unsigned long long r;

    if (((unsigned long long)x & 0xffffffff00000000ull) != 0) {
        func_02093b08();
    }
    r = ((unsigned long long)data_0219acd8.counter << 28) | (x >> 4);
    data_0219acd8.counter++;
    return r;
}
