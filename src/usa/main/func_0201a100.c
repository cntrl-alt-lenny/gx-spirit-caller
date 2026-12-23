extern int func_020191dc(int x);
extern void func_02018a50(void *arg0, void *arg1);
typedef struct {
    char pad[0xa74];
    unsigned int flags;
} State;
extern State data_02104e6c;
extern const unsigned short data_020b594e[];

void func_0201a100(int x) {
    int n = func_020191dc(x) - 0x44;
    data_02104e6c.flags |= 1 << n;
    func_02018a50(data_020b594e[n], 1);
}

