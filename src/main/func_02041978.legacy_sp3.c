#include <nitro/os_thread.h>
extern char data_020fe78c[];
extern int data_0219ef1c;
extern void func_02041520(void);
extern int func_02041ca8(char *);
extern int func_02041da8(void *);
extern void func_02041dbc(char *);
extern int func_02041e18(char *);
extern void func_0207034c(void);
extern int func_0207039c(void);
extern unsigned int func_02070430(int,int);
extern void func_0207092c(int);
extern int func_02070a38(int *);
extern void func_02070bac(void);
extern void func_02070c40(void);
extern int func_02070d34(void);
extern void func_02070f24(void);
extern void func_02070f44(void);
extern void func_02070f78(int,int,int);
extern void func_02071010(void);
extern void func_020746ec(int);
extern void func_02077a88(int,int);
extern void func_02092748(OSMutex *);
extern void func_020927b8(char *);
extern long long func_020930b0(void);
extern void func_020945f4(void *,int,int);
extern void func_02094688(const void *,void *,int);
extern int func_020aaddc(const char *);
extern unsigned long long func_020b3808(unsigned long long,unsigned long long);
typedef struct { char *data; char *cur; char *end; int size; } Buffer;
void func_02041978(char *self) {
    int timeout = *(int *)(self + 0x101c);
    char *settings;
    char *conn;
    Buffer *buf;
    int address;
    const char *request;
    int count;
    unsigned long long start;
    int n;
    char *src;
    int parsed;
    settings = self + 0x1134;
    conn = self + 0x1198;
    buf = (Buffer *)(self + 0x1a04);
    parsed = 0;
    if (timeout <= 0) timeout = 60000;
    func_02041dbc(self);
    address = func_02041da8(self);
    if (address == 0) { *(int *)(self + 0x1020) = 2; return; }
    func_02070f44();
    if (*(int *)(self + 0x112c) == 1) {
        func_020945f4(conn,0,0x830);
        *(void (**)(void))(conn + 0x810) = func_02041520;
        *(int *)(conn + 0x800) = *(int *)(self + 0x1124);
        *(char **)(settings + 0xc) = conn;
        func_02077a88((int)data_020fe78c,11);
        func_020746ec(1);
    }
    func_02070f78(0,*(unsigned short *)(self + 0x1130),address);
    if (func_02070d34() != 0) {
        *(int *)(self + 0x1020) = 3;
        func_02070f24(); func_02071010(); return;
    }
    request = *(char **)(self + 0x19f4);
    count = (int)func_02070430((int)request,func_020aaddc(request));
    if (count <= 0) { *(int *)(self + 0x1020) = 5; }
    else {
        func_0207034c();
        if (func_02041e18(self) == 0) { *(int *)(self + 0x1020) = 7; }
        else {
            buf->cur = buf->data;
            buf->end = buf->data + buf->size;
            start = func_020930b0();
            for (;;) {
                if (data_0219ef1c == 0) { *(int *)(self + 0x1020) = 5; goto cleanup; }
                count = func_0207039c();
                if (count < 0) {
                    break;
                }
                if (count > 0) {
                    start = func_020930b0();
                    src = (char *)func_02070a38(&count);
                    if (src == 0) {
                        break;
                    }
                    n = count < buf->end - 1 - buf->cur ? count : buf->end - 1 - buf->cur;
                    func_02094688(src,buf->cur,n);
                    buf->cur += n;
                    *buf->cur = 0;
                    if (parsed == 1) {
                        func_020927b8(self + 0x1a14);
                        *(int *)(self + 0x1a30) += n;
                        func_02092748((OSMutex *)(self + 0x1a14));
                    } else parsed = func_02041ca8(self);
                    if ((unsigned int)count > (unsigned int)n) {
                        func_0207092c(count);
                        break;
                    }
                    func_0207092c(n);
                }
                if (*(int *)(self + 0x1a2c) >= 0 && *(int *)(self + 0x1a30) >= *(int *)(self + 0x1a2c)) {
                    break;
                }
                if (func_020b3808((func_020930b0() - start) << 6,33514) > (unsigned long long)(long long)timeout) { *(int *)(self + 0x1020) = 6; goto cleanup; }
                if (func_02041e18(self) == 0) { *(int *)(self + 0x1020) = 7; goto cleanup; }
            }
            func_02070c40(); func_02070bac(); func_02070f24(); func_02071010();
            *(int *)(self + 0x1020) = 8; return;
        }
    }
cleanup:
    func_02070c40(); func_02070bac(); func_02070f24(); func_02071010();
}
