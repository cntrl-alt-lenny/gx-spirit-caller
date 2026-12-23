typedef struct {
    unsigned short state;
    char rest[0x7be];
} Node;

typedef struct {
    char pad0[0x168c];
    Node node;
    unsigned char busy;
} Work;

extern Work *data_ov004_02293c2c;
extern int func_0209e788(int *buf);
extern int func_0209efe8(int a0);
extern int func_0209f030(int a0);
extern void func_ov004_021f7c54(void *arg);

int func_ov004_021f7d38(void)
{
    data_ov004_02293c2c->busy = 1;
    func_0209e788((int *)&data_ov004_02293c2c->node);
    if (data_ov004_02293c2c->node.state != 2) {
        if (func_0209f030((int)func_ov004_021f7c54) != 2) {
            return 0;
        }
        do {
            func_0209e788((int *)&data_ov004_02293c2c->node);
        } while (data_ov004_02293c2c->node.state != 2);
    }
    if (func_0209efe8((int)func_ov004_021f7c54) != 2) {
        return 0;
    }
    return 1;
}
