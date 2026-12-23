#include <nitro/g2.h>
#include <nitro/mi.h>
#include <nitro/os_format.h>

typedef struct { char pad[0x18]; unsigned int f18; char pad2[4]; unsigned int f20; } state_02001d98_t;
extern void func_02001d48(int arg);
extern void func_02001d64(void *p,int b,int c);
extern void func_02001d78(state_02001d98_t *p,int v);
extern void func_02004f3c(int a,char *b,int c,int d,int e,int f);
extern int func_020054d4(int a0,int a1,int a2);
extern int func_02005538(char *a0,int a1,int a2);
extern char *func_0202c06c(int id);
extern int func_ov006_021b9cec(int unused,int x,int value);
extern int func_ov006_021b9d08(int unused,unsigned char *out,int value);
extern char data_ov006_0224f328[];
extern unsigned short data_ov006_02257428[];
extern struct { int pad; unsigned int mode:3; } data_02104e6c;
int func_ov006_021bf198(char *obj) {
    char text[64];
    unsigned char number[32];
    char *buf;
    char *str = data_ov006_0224f328;
    int count;
    int width;
    buf = G2S_GetBG3CharPtr();
    count = data_ov006_02257428[0x36];
    MIi_CpuClearFast(0,buf+0x40,0x800);
    func_02001d48(data_02104e6c.mode);
    if (data_02104e6c.mode == 0) func_02001d64(obj+4,9,0);
    else func_02001d78((state_02001d98_t *)(obj+4),5);
    if (data_02104e6c.mode != 0) str = func_0202c06c(0x482);
    else if (count == 0) str = func_0202c06c(0x47f);
    else if (count < 10) {
        if (data_02104e6c.mode == 0) func_ov006_021b9d08((int)str,number,10-count < 0 ? -(10-count) : 10-count);
        else func_ov006_021b9cec((int)str,(int)number,10-count < 0 ? -(10-count) : 10-count);
        OS_SPrintf(text,func_0202c06c(0x480),number);
        str = text;
    } else str = func_0202c06c(0x481);
    if (data_02104e6c.mode == 0) width = func_020054d4((int)str,10,9);
    else width = func_02005538(str,10,5);
    func_02004f3c((int)(obj+4),str,(int)(buf+0x40),164-width/2,4,10);
    func_02001d64(obj+4,0,0);
    func_02001d78((state_02001d98_t *)(obj+4),-1);
    return 1;
}
