typedef struct Obj { char pad[8]; int f8; int fc; } Obj;
typedef struct Thread { char pad[0x6c]; int id; } Thread;
typedef struct { int pad; Thread *current; } ThreadState;
typedef struct { char pad[0x1c]; int value; } State;
typedef void (*Callback)(int);
extern Obj data_021aa050;
extern ThreadState data_021a62f0;
extern State data_021a9f60;
extern State data_021a9f84;
extern Callback data_021aa384[];
extern int func_020925a4(Obj *o);
extern void func_02092660(Obj *o);
extern void func_020926d0(char *self);
extern void func_020a6a60(void *arg);
int func_020aabb8(int n) {
    Callback callback;
    if (n < 1 || n > 7) return -1;
    if (func_020925a4(&data_021aa050) == 0) {
        data_021a9f60.value = data_021a62f0.current->id;
        data_021a9f84.value = 1;
    } else if (data_021a9f60.value == data_021a62f0.current->id) {
        data_021a9f84.value++;
    } else {
        func_020926d0((char *)&data_021aa050);
        data_021a9f60.value = data_021a62f0.current->id;
        data_021a9f84.value = 1;
    }
    callback = data_021aa384[n - 1];
    if (callback != (Callback)1) data_021aa384[n - 1] = 0;
    if (--data_021a9f84.value == 0) func_02092660(&data_021aa050);
    if (callback == (Callback)1 || (callback == 0 && n == 1)) return 0;
    if (callback == 0) func_020a6a60(0);
    callback(n);
    return 0;
}
