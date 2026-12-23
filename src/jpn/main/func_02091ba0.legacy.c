typedef struct { unsigned int state; int value; char pad[0x64 - 8]; int flag; } Thread;
extern int data_021a62d8;
extern void func_02092184(unsigned int *, unsigned int, unsigned int);
extern void func_02091b5c(int);
extern void func_0209223c(Thread *);
void func_02091ba0(Thread *thread, int value) {
    if (data_021a62d8) {
        func_02092184((unsigned int *)thread, (unsigned int)func_02091b5c, data_021a62d8);
        thread->value = value;
        thread->state |= 0x80;
        thread->flag = 1;
        func_0209223c(thread);
    } else { func_02091b5c(value); }
}
