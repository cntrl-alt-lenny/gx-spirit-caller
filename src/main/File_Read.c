typedef struct {
    char _pad_00[0x2c];
    int pos;
} strm_t;

extern int OS_IsThreadAvailable(void);
extern unsigned int func_020931e8(void);
extern unsigned int OS_IsAlarmAvailable(void);
extern int func_02038984(int *pos, void *buf, int len, int wait);

int File_Read(strm_t *file, void *dst, int length) {
    int pos;
    int wrap;
    int n;
    int flag = 1;

    if (!OS_IsThreadAvailable() || !func_020931e8() || !OS_IsAlarmAvailable()) {
        flag = 0;
    }

    pos = file->pos;
    wrap = pos & 0x1ff;
    if (wrap != 0) {
        wrap = 0x200 - wrap;
        if (length <= wrap) {
            return func_02038984(&pos, dst, length, flag);
        }
        n = func_02038984(&pos, dst, wrap, flag);
        if (wrap != n) {
            return wrap;
        }
        pos = pos + wrap;
        dst = (char *)dst + wrap;
        length = length - wrap;
    }
    return wrap + func_02038984(&pos, dst, length, flag);
}
