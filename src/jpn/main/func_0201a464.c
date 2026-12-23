typedef struct {
    unsigned int low : 10;
    unsigned int active : 1;
    unsigned int high : 21;
} Flags;

typedef struct {
    char pad[0x8f8];
    Flags flags;
} SystemWork;

extern char *GetSystemWork(void);
/* Original call supplies no arguments to the four-parameter forwarding thunk. */
extern int func_0201908c();
extern int func_0201a420(int arg);
extern void func_0200a250(int a0);

int func_0201a464(void) {
    SystemWork *work = (SystemWork *)GetSystemWork();
    int result;
    result = func_0201a420(func_0201908c());
    if (result != 0) {
        if (work->flags.active == 0) {
            work->flags.active = 1;
            func_0200a250(5);
        }
    }
    return result;
}

