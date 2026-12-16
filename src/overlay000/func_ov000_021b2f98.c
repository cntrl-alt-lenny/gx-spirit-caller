extern int OS_SPrintf(char *buf, const char *fmt, ...);
extern int func_02006b10(void *arg);
extern const char data_ov000_021c7328[];
extern const char data_ov000_021c7340[];
extern const char data_ov000_021c7348[];

int func_ov000_021b2f98(char *path, int value) {
    OS_SPrintf(path, data_ov000_021c7328, (value & 0xff0000) >> 16,
               (value & 0xff00) >> 8, value & 0xff);
    if (func_02006b10(path)) {
        return 1;
    }
    OS_SPrintf(path, data_ov000_021c7340, data_ov000_021c7348);
    return 0;
}
