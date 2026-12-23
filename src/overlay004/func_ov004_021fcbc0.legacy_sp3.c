typedef struct Ov004State Ov004State;

extern Ov004State *data_ov004_02293c68;
extern int func_0209eee0(void (*callback)(void *), Ov004State *state);
extern void func_ov004_021fcb3c(void *arg);
extern void func_ov004_021fcc10(int value);
extern void func_ov004_021fcc30(int state);

int func_ov004_021fcbc0(void) {
    int result;

    func_ov004_021fcc30(3);
    result = func_0209eee0(func_ov004_021fcb3c, data_ov004_02293c68);
    if (result == 2) {
        return 1;
    }
    func_ov004_021fcc10(result);
    func_ov004_021fcc30(9);
    return 0;
}
