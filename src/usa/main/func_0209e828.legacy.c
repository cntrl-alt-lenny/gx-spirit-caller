typedef struct Callback Callback;

extern void *func_0209dbb4(void);
extern int func_0209da94(int count, ...);
extern void func_020927e4(void *ptr, int size);
extern void func_0209dd68(int idx, int b);
/* The original supplies only the one payload word consumed by count=1. */
extern int func_0209dc3c();
typedef struct { int f0; unsigned char *inner; } Obj;
int func_0209e828(void (*callback)(Callback *), unsigned int index) {
    Obj *obj = func_0209dbb4();
    int result = func_0209da94(5, 7, 9, 8, 10, 11);
    if (result != 0) return result;
    if (*(unsigned short *)obj->inner == 7 || *(unsigned short *)obj->inner == 9) {
        if (index < 1 || index > 15) return 6;
        func_020927e4(obj->inner + 0x182, 2);
        if ((*(unsigned short *)(obj->inner + 0x182) & (1 << index)) == 0) return 7;
    } else {
        if (index != 0) return 6;
    }
    func_0209dd68(13, (int)callback);
    result = func_0209dc3c(13, 1, 1 << index);
    return result == 0 ? 2 : result;
}
