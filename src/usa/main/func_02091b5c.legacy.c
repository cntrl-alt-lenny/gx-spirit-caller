typedef struct {
    char pad[0xb4];
    void (*callback)(int);
} Thread;
extern Thread **data_021a62e8;
extern void OS_DisableIrq(void);
extern void func_02091afc(void);

void func_02091b5c(int value) {
    Thread *thread = *data_021a62e8;
    void (*callback)(int) = thread->callback;
    if (callback != 0) {
        thread->callback = 0;
        callback(value);
        OS_DisableIrq();
    }
    func_02091afc();
}
