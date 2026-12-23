#include <nitro/os_thread.h>
extern char data_020fe6ac[];
extern int data_0219ee3c;
extern void func_020414d0(void);
extern int func_02041c58(void *);
extern int func_02041d58(void *);
extern void func_02041d6c(char *);
extern int func_02041dc8(char *);
extern void func_02070264(void);
extern int func_020702b4(void);
extern unsigned int func_02070348(int,int);
extern void func_02070844(int);
extern int func_02070950(int *);
extern void func_02070ac4(void);
extern void func_02070b58(void);
extern int func_02070c4c(void);
extern void func_02070e3c(void);
extern void func_02070e5c(void);
extern void func_02070e90(int,int,int);
extern void func_02070f28(void);
extern void func_02074604(int);
extern void func_020779a0(int,int);
extern void func_02092660(OSMutex *);
extern void func_020926d0(char *);
extern long long func_02092fc8(void);
extern void func_02094500(void *,int,int);
extern void func_02094688(const void *,void *,int);
extern int func_020aace8(const char *);
extern unsigned long long _ll_udiv(unsigned long long,unsigned long long);
typedef struct { char *data; char *cur; char *end; int size; } Buffer;
void func_02041928(char *self) {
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
    func_02041d6c(self);
    address = func_02041d58(self);
    if (address == 0) { *(int *)(self + 0x1020) = 2; return; }
    func_02070e5c();
    if (*(int *)(self + 0x112c) == 1) {
        func_02094500(conn,0,0x830);
        *(void (**)(void))(conn + 0x810) = func_020414d0;
        *(int *)(conn + 0x800) = *(int *)(self + 0x1124);
        *(char **)(settings + 0xc) = conn;
        func_020779a0((int)data_020fe6ac,11);
        func_02074604(1);
    }
    func_02070e90(0,*(unsigned short *)(self + 0x1130),address);
    if (func_02070c4c() != 0) {
        *(int *)(self + 0x1020) = 3;
        func_02070e3c(); func_02070f28(); return;
    }
    request = *(char **)(self + 0x19f4);
    count = (int)func_02070348((int)request,func_020aace8(request));
    if (count <= 0) { *(int *)(self + 0x1020) = 5; }
    else {
        func_02070264();
        if (func_02041dc8(self) == 0) { *(int *)(self + 0x1020) = 7; }
        else {
            buf->cur = buf->data;
            buf->end = buf->data + buf->size;
            start = func_02092fc8();
            for (;;) {
                if (data_0219ee3c == 0) { *(int *)(self + 0x1020) = 5; goto cleanup; }
                count = func_020702b4();
                if (count < 0) {
                    break;
                }
                if (count > 0) {
                    start = func_02092fc8();
                    src = (char *)func_02070950(&count);
                    if (src == 0) {
                        break;
                    }
                    n = count < buf->end - 1 - buf->cur ? count : buf->end - 1 - buf->cur;
                    func_02094688(src,buf->cur,n);
                    buf->cur += n;
                    *buf->cur = 0;
                    if (parsed == 1) {
                        func_020926d0(self + 0x1a14);
                        *(int *)(self + 0x1a30) += n;
                        func_02092660((OSMutex *)(self + 0x1a14));
                    } else parsed = func_02041c58(self);
                    if ((unsigned int)count > (unsigned int)n) {
                        func_02070844(count);
                        break;
                    }
                    func_02070844(n);
                }
                if (*(int *)(self + 0x1a2c) >= 0 && *(int *)(self + 0x1a30) >= *(int *)(self + 0x1a2c)) {
                    break;
                }
                if (_ll_udiv((func_02092fc8() - start) << 6,33514) > (unsigned long long)(long long)timeout) { *(int *)(self + 0x1020) = 6; goto cleanup; }
                if (func_02041dc8(self) == 0) { *(int *)(self + 0x1020) = 7; goto cleanup; }
            }
            func_02070b58(); func_02070ac4(); func_02070e3c(); func_02070f28();
            *(int *)(self + 0x1020) = 8; return;
        }
    }
cleanup:
    func_02070b58(); func_02070ac4(); func_02070e3c(); func_02070f28();
}
