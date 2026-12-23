typedef struct {
    char pad[0xa74];
    unsigned int flags;
} State;
extern State data_02104e5c;
void func_02007f1c(void) {
    data_02104e5c.flags = 0;
    data_02104e5c.flags |= 0x21;
    data_02104e5c.flags |= 0x8400;
    data_02104e5c.flags |= 0x52000000;
}

