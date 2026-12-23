typedef unsigned char u8;
typedef unsigned long long u64;
typedef unsigned int u32;
typedef struct {
    u64 x;
    u64 mul;
    u64 add;
} RandContext;
extern RandContext data_0219d9f4;
extern void func_02093a20(u8 *macAddress);
extern u64 func_02092fc8(void);
u32 func_02045948(u32 limit) {
    if (data_0219d9f4.x == 0 && data_0219d9f4.mul == 0 && data_0219d9f4.add == 0) {
        u64 seed;
        func_02093a20((u8 *)&seed);
        seed = ((seed >> 24) & 0xffffff) | (func_02092fc8() << 24);
        data_0219d9f4.x = seed;
        data_0219d9f4.mul = 0x5d588b656c078965ULL;
        data_0219d9f4.add = 0x269ec3;
    }
    data_0219d9f4.x = data_0219d9f4.mul * data_0219d9f4.x + data_0219d9f4.add;
    if (limit == 0) return data_0219d9f4.x >> 32;
    return ((data_0219d9f4.x >> 32) * limit) >> 32;
}
