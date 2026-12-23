typedef struct {
    char   _0[0x18];
    void *(*alloc)(int size);
} vt_0206c074_t;

extern vt_0206c074_t *data_0219ebf8;
extern char data_0219ec40[];
extern void *data_0219ec3c;
extern void OS_InitMessageQueue(void *p, int a1, int a2);
extern void SOCLi_FreeCommandPacket(void *a0);

int SOCLi_StartupCommandPacketQueue(int n) {
    int body = (n * 0x2c + 3) & ~3;
    int hdr = (n * 4 + 3) & ~3;
    char *mem;
    char *p;

    mem = data_0219ebf8->alloc(body + hdr);
    if (mem == 0) {
        return -1;
    }
    OS_InitMessageQueue(data_0219ec40, (int)mem, n);
    for (p = mem + hdr; n > 0; n--, p += 0x2c) {
        SOCLi_FreeCommandPacket(p);
    }
    data_0219ec3c = mem;
    return 0;
}
