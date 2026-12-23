typedef struct {
    int a;
    int b;
} pair_0206e1e8_t;

extern pair_0206e1e8_t data_0219ee54;
extern int func_0206e100(void);

int func_0206e174(int a, int b) {
    if (func_0206e100() == 0) {
        return -0x27;
    }
    data_0219ee54.a = a;
    data_0219ee54.b = b;
    return 0;
}
