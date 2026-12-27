#include <nitro/os_thread.h>
#include <nitro/cps_soc.h>
#include <nitro/mi.h>
#include <nitro/os_sync.h>
#include <nitro/os_time.h>

extern char data_020fe78c[];
extern int gOwnIpAddress;
extern unsigned int func_02041520(unsigned int errors);
extern int func_02041ca8(void *self);
extern int func_02041da8(void *);
extern void func_02041dbc(char *self);
extern int func_02041e18(char *self);
extern void func_0207034c(void);
extern int CPS_SocGetLength(void);
extern unsigned int CPS_SocWrite(int data,int size);
extern int CPS_SocRead(int *out);
extern void CPS_TcpClose(void);
extern void CPS_TcpShutdown(void);
extern int CPS_TcpConnect(void);
extern void func_02070f78(int,int,int);
extern void CPS_SetSsl(int enabled);
extern void CPS_SetRootCa(int certificates,int count);
extern void func_02094688(const void *,void *,int);
extern int func_020aaddc(const char *);
extern unsigned long long _ll_udiv(unsigned long long,unsigned long long);
typedef struct { char *data; char *cur; char *end; int size; } Buffer;
void DwcHttp_RunRequestThread(char *self) {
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
    CPS_SocUse();
    if (*(int *)(self + 0x112c) == 1) {
        MI_CpuFill8(conn,0,0x830);
        *(unsigned int (**)(unsigned int errors))(conn + 0x810) = func_02041520;
        *(int *)(conn + 0x800) = *(int *)(self + 0x1124);
        *(char **)(settings + 0xc) = conn;
        CPS_SetRootCa((int)data_020fe78c,11);
        CPS_SetSsl(1);
    }
    func_02070f78(0,*(unsigned short *)(self + 0x1130),address);
    if (CPS_TcpConnect() != 0) {
        *(int *)(self + 0x1020) = 3;
        CPS_SocRelease(); CPS_SocUnRegister(); return;
    }
    request = *(char **)(self + 0x19f4);
    count = (int)CPS_SocWrite((int)request,func_020aaddc(request));
    if (count <= 0) { *(int *)(self + 0x1020) = 5; }
    else {
        func_0207034c();
        if (func_02041e18(self) == 0) { *(int *)(self + 0x1020) = 7; }
        else {
            buf->cur = buf->data;
            buf->end = buf->data + buf->size;
            start = OS_GetTick();
            for (;;) {
                if (gOwnIpAddress == 0) { *(int *)(self + 0x1020) = 5; goto cleanup; }
                count = CPS_SocGetLength();
                if (count < 0) {
                    break;
                }
                if (count > 0) {
                    start = OS_GetTick();
                    src = (char *)CPS_SocRead(&count);
                    if (src == 0) {
                        break;
                    }
                    n = count < buf->end - 1 - buf->cur ? count : buf->end - 1 - buf->cur;
                    func_02094688(src,buf->cur,n);
                    buf->cur += n;
                    *buf->cur = 0;
                    if (parsed == 1) {
                        OS_LockMutex(self + 0x1a14);
                        *(int *)(self + 0x1a30) += n;
                        OS_UnlockMutex((OSMutex *)(self + 0x1a14));
                    } else parsed = func_02041ca8(self);
                    if ((unsigned int)count > (unsigned int)n) {
                        CPS_SocConsume(count);
                        break;
                    }
                    CPS_SocConsume(n);
                }
                if (*(int *)(self + 0x1a2c) >= 0 && *(int *)(self + 0x1a30) >= *(int *)(self + 0x1a2c)) {
                    break;
                }
                if (_ll_udiv((OS_GetTick() - start) << 6,33514) > (unsigned long long)(long long)timeout) { *(int *)(self + 0x1020) = 6; goto cleanup; }
                if (func_02041e18(self) == 0) { *(int *)(self + 0x1020) = 7; goto cleanup; }
            }
            CPS_TcpShutdown(); CPS_TcpClose(); CPS_SocRelease(); CPS_SocUnRegister();
            *(int *)(self + 0x1020) = 8; return;
        }
    }
cleanup:
    CPS_TcpShutdown(); CPS_TcpClose(); CPS_SocRelease(); CPS_SocUnRegister();
}
