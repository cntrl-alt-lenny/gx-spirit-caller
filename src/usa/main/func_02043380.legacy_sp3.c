typedef struct { int f_0; int f_4; int f_8; int f_c; } state_021_4clear_t;
typedef struct { void *(*alloc)(const void *, int); int b; int c; } Config;
extern char *data_0219d910;
extern void *data_0219d91c;
extern int data_0219d918;
extern char data_020feac4[];
extern char data_020fead8[];
extern void func_02094500(void *, int, unsigned int);
extern void func_0209275c(state_021_4clear_t *p);
extern void func_02043118(void);
int func_02043380(Config *arg) {
    void *(*alloc)(const void *, int) = arg->alloc;
    if (data_0219d910 != 0) return 4;
    data_0219d910 = alloc(data_020feac4, 0x11f4);
    if (data_0219d910 == 0) return 4;
    func_02094500(data_0219d910, 0, 0x11f4);
    *(int *)(data_0219d910 + 0x1004) = 0xfffe7961;
    *(Config *)(data_0219d910 + 0x1108) = *arg;
    if (data_0219d91c != 0) return 4;
    data_0219d91c = alloc(data_020fead8, 0x1c10);
    if (data_0219d91c == 0) return 4;
    data_0219d918 = 0;
    func_0209275c((state_021_4clear_t *)(data_0219d910 + 0x11dc));
    func_02043118();
    return 0;
}
