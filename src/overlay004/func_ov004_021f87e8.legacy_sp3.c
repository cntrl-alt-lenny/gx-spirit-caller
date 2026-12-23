typedef struct {
    unsigned char unk_000[0x4c0];
    unsigned char ip[4];
} Work;

extern int OS_SPrintf(char *dst, const char *fmt, ...);
extern Work *data_ov004_02293c30;
extern const char data_ov004_0220b0a4[];

void func_ov004_021f87e8(char *dst)
{
    unsigned char *ip = data_ov004_02293c30->ip;

    OS_SPrintf(dst, data_ov004_0220b0a4, ip[0], ip[1], ip[2], ip[3]);
}
