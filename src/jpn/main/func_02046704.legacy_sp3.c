extern char *data_0219da0c;
extern void *func_0204681c(int key);
extern unsigned char func_020467ec(void);
extern void *func_02046778(int i);

void *func_02046704(int id, int count) {
    unsigned char i;
    for (i = 0; i < count; i++) {
        if (id == *(int *)(data_0219da0c + i * 4 + 0x448)) {
            break;
        }
    }
    if (i >= count) {
        return 0;
    }
    func_0204681c(*(unsigned char *)(data_0219da0c + i + 0x61c));
    return func_02046778(func_020467ec());
}
