typedef struct {
    unsigned char b[4];
} Ov004Addr;

typedef struct {
    unsigned char unk_000[0x4cc];
    Ov004Addr addr;
} Ov004Work02293c30;

extern Ov004Work02293c30 *data_ov004_02293c30;
extern const signed char data_ov004_0220b0a4[];
extern int OS_SPrintf(signed char *buffer, const signed char *format, ...);

void func_ov004_021f86c0(signed char *buffer) {
    Ov004Addr *addr = &data_ov004_02293c30->addr;
    OS_SPrintf(buffer, data_ov004_0220b0a4, addr->b[0], addr->b[1], addr->b[2], addr->b[3]);
}
