typedef struct {
    unsigned char unk0[0x4c8];
    unsigned char addr[4];
} Unk02293c30;

extern Unk02293c30 *data_ov004_02293c30;
extern char data_ov004_0220b0a4[];
extern int OS_SPrintf(char *dst, const char *fmt, ...);

static inline void Format(char *dst, const unsigned char *a) {
    OS_SPrintf(dst, data_ov004_0220b0a4, a[0], a[1], a[2], a[3]);
}

void func_ov004_021f870c(char *dst) {
    Format(dst, data_ov004_02293c30->addr);
}
