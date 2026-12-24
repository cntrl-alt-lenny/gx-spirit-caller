typedef struct {
    char pad0[0xde8];
    int unkde8;
} Session;

extern void func_02045894(int *p);
extern void func_02045830(int n);
extern void func_02045780(void);

int func_020332c4(Session *self, int flag) {
    func_02045894(&self->unkde8);
    if (flag != 0) {
        func_02045830(2);
    }
    func_02045780();
    return 0;
}
