extern unsigned int func_0201ab44(void);

void func_ov000_021b0f3c(int *value, int *code, int *variant) {
    switch (*code) {
    case 0xf:
        *value = func_0201ab44() + 1;
        break;
    case 0x32:
        switch (*value) {
        case 2:
            *code = 0x39;
            break;
        case 3:
            *code = 0x41;
            break;
        }
        break;
    }
}
