typedef struct Obj { char pad[8]; int f8; int fc; } Obj;
extern int func_020925a4(Obj *o);
extern void func_02092660(Obj *o);
extern void func_020926d0(char *self);
extern int func_020acd20(void *, int);
extern int func_020a9480(int a, int b, int c);
extern int func_020a8c5c(int (*callback)(int,int,int), void *, const char *, char *);
extern char data_02102684[];
extern char data_021a62f0[];
extern Obj data_021a9f60;
extern Obj data_021a9f84;
extern Obj data_021a9ff0;
int func_020a94f0(const char *fmt, ...) {
    char *ap;
    int result;
    if (func_020acd20(data_02102684, -1) >= 0) return -1;
    if (func_020925a4(&data_021a9ff0) == 0) {
        data_021a9f60.fc = *(int *)(*(char **)(data_021a62f0 + 4) + 0x6c);
        data_021a9f84.fc = 1;
    } else if (data_021a9f60.fc == *(int *)(*(char **)(data_021a62f0 + 4) + 0x6c)) {
        data_021a9f84.fc = data_021a9f84.fc + 1;
    } else {
        func_020926d0((char *)&data_021a9ff0);
        data_021a9f60.fc = *(int *)(*(char **)(data_021a62f0 + 4) + 0x6c);
        data_021a9f84.fc = 1;
    }
    ap = (char *)(((unsigned int)&fmt & ~3u) + 4);
    result = func_020a8c5c(func_020a9480, data_02102684, fmt, ap);
    if (--data_021a9f84.fc == 0) func_02092660(&data_021a9ff0);
    return result;
}

