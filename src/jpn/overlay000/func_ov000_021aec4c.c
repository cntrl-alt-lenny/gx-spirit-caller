typedef struct {
    char pad[0x2ac];
    unsigned int : 22;
    unsigned int mode : 8;
    unsigned int : 2;
    unsigned int value : 8;
    unsigned int input : 8;
    unsigned int : 16;
} State;
extern State data_ov000_021c74ac;
void func_ov000_021aec4c(int input, int divisor) {
    data_ov000_021c74ac.input = input;
    data_ov000_021c74ac.mode = 255;
    data_ov000_021c74ac.value = 255 / divisor;
}
