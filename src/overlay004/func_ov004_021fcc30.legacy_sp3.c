typedef struct {
    char pad0[0x40];
    int state;
} Work;

typedef void (*PrintFunc)(int level, const char *fmt, const char *name);

extern PrintFunc data_ov004_02293c64;
extern Work *data_ov004_02293c68;
extern const char *data_ov004_0220b280[];
extern const char data_ov004_0220b4a0[];
extern const char data_ov004_0220b4a8[];

void func_ov004_021fcc30(int state) {
    if (data_ov004_02293c64 != 0) {
        data_ov004_02293c64(0x8000000, data_ov004_0220b4a0, data_ov004_0220b280[data_ov004_02293c68->state]);
    }
    data_ov004_02293c68->state = state;
    if (data_ov004_02293c64 != 0) {
        data_ov004_02293c64(0x8000000, data_ov004_0220b4a8, data_ov004_0220b280[data_ov004_02293c68->state]);
    }
}
