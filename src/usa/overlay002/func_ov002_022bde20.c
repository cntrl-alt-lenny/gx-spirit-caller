extern int Fill32(int val, void *dst, int size);
extern int func_ov002_022bdea4(void *a, void *b);
extern int func_02005994(void *buf, char *base, unsigned short val, int size, int (*fn)(void *, void *));
extern int data_020c79e0;
extern char data_020c79e4[];

typedef unsigned short u16;

char *func_ov002_022bde20(int arg0) {
    struct { u16 a; u16 b; } local;
    char *base = data_020c79e4;
    int result;
    Fill32(0, &local, 4);
    local.a = (u16)arg0;
    result = func_02005994(&local, base, (u16)data_020c79e0, 4, func_ov002_022bdea4);
    if (result >= 0 && (unsigned int)result < (unsigned int)data_020c79e0) {
        return base + result * 4;
    }
    return 0;
}
