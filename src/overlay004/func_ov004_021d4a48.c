typedef unsigned int u32;
typedef unsigned long long u64;
extern char data_ov004_02209fd0[];
extern void *func_0203268c(void);
extern u64 func_02033308(void *p);
extern void func_ov004_021d3e9c(u32 *out, u64 value);
extern int OS_SNPrintf(char *buffer, int bufsz, const char *format, ...);

static inline unsigned int take_flag(void *rec) {
    char *p = rec;
    int result;
    if (*(int *)(p + 0x38) != 0) {
        *(int *)(p + 0x38) = 0;
        result = 1;
    } else result = 0;
    return result;
}

void func_ov004_021d4a48(void *rec) {
    char *p = rec;
    u32 out[3];
    if (take_flag(rec) != 0) {
        func_ov004_021d3e9c(out, func_02033308(func_0203268c()));
        OS_SNPrintf(p + 0x50, 0x200, data_ov004_02209fd0, out[0], out[1], out[2]);
    }
    *(int *)(p + 0x30) = 0x18;
    *(int *)(p + 0x38) = 1;
    *(int *)(p + 0x3c) = 0;
}
