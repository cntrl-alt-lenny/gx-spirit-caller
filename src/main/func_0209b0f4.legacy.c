typedef struct { unsigned short ready; unsigned short *out; } Result;
typedef struct { int busy; void (*callback)(int result, int *out); int *out; unsigned int *value; } State;
extern State data_021a83e4;
extern Result data_021a840c[5];
extern int func_0209b4e4(void);
extern void func_0209adb4(int command);

/* func_0209b0f4: ask for value `index`. func_0209b298 stores the answer in *value. */
int func_0209b0f4(int index, unsigned short *value, void (*callback)(int result, int *out), int *out) {
    if (func_0209b4e4() == 0) return 1;
    data_021a840c[index].ready = 0;
    data_021a83e4.callback = callback;
    data_021a83e4.out = out;
    data_021a840c[index].out = value;
    func_0209adb4((index & 0xff) | 0x03006500);
    return 0;
}
