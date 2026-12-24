typedef struct {
    char pad0[0x108];
    int busy;
    char pad1[0xcc];
    int status;
} State;

extern void func_0205ff4c(void *p, char *msg);
extern int func_02056810(int *self, int value);
extern char data_020ffb30[];

int func_020555e0(int *self, int value) {
    State *state;
    int result;
    if (self == 0 || (state = (State *)*self) == 0) return 2;
    if (state->busy != 0) return 0;
    if (state->status == 4) {
        func_0205ff4c(self, data_020ffb30);
        return 2;
    }
    result = func_02056810(self, value);
    if (result == 0) return 0;
    return result;
}
