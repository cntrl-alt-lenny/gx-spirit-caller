typedef struct {
    char pad0[0x108];
    int busy;
    char pad1[0xcc];
    int status;
} State;

extern void Gpi_SetErrorString(void *context, char *message);
extern int func_02056810(int *pp, int key);
extern char data_020ffb30[];

int func_020555e0(int *self, int value) {
    State *state;
    int result;
    if (self == 0 || (state = (State *)*self) == 0) return 2;
    if (state->busy != 0) return 0;
    if (state->status == 4) {
        Gpi_SetErrorString(self, data_020ffb30);
        return 2;
    }
    result = func_02056810(self, value);
    if (result == 0) return 0;
    return result;
}
