#include <nitro/mi.h>
#include <nitro/os_time.h>
#include <runtime/string.h>

typedef unsigned long long u64;
typedef struct Config {
    unsigned short name[26];
    char text[12];
    void *(*alloc)(int, int);
    void (*tail)(int, void *, int);
} Config;
extern char *gDwcLogin;
extern int data_0219db94;
extern void (*data_0219db9c)(void *,void *,int);
extern void func_02040208(int *out);
extern int func_0204029c(void);
extern void DwcAuth_FreeResources(void);
extern int func_020404dc(Config *config, void *arg);
extern void Dwc_FreeMemory(int a, void *b, int c);
extern void *func_0204547c(int a,int b);
extern int func_0204591c(unsigned short *arr);
extern void func_02047d74(int a,int b,int c,int d);
extern void DwcLogin_HandleGpConnect(void *pp,void *res,int user);
extern void DwcLogin_FailLogin(int,int);
extern int DWCi_Acc_IsAuthentic(void *p);
extern void func_02094688(const void *,void *,unsigned int);
extern u64 _ll_udiv(u64,u64);
void DwcLogin_PollAuthentication(void) {
    struct { int code; char pad[0x46]; char a[0x12d]; char b[0x4d]; } first;
    int second[113];
    Config config;
    if (func_0204029c()==0x15) {
        func_02040208(&first.code);
        strcpy(gDwcLogin+0x48,first.a);
        strcpy(gDwcLogin+0x148,first.b);
        DwcAuth_FreeResources();
        Dwc_FreeMemory(0,*(void **)(gDwcLogin+0x24),0);
        *(void **)(gDwcLogin+0x24)=0;
        if (DWCi_Acc_IsAuthentic(*(void **)(gDwcLogin+0x1c))) {
            data_0219db9c(gDwcLogin+0x48,gDwcLogin+0x148,data_0219db94);
        } else {
            func_02047d74((int)(gDwcLogin+0x48),(int)(gDwcLogin+0x148),(int)DwcLogin_HandleGpConnect,3);
        }
    } else {
        if (func_0204029c()==0) return;
        if (_ll_udiv((OS_GetTick()-*(u64 *)(gDwcLogin+0x28))<<6,0x82ea)>0x2710) {
            func_02040208(second);
            DwcAuth_FreeResources();
            Dwc_FreeMemory(0,*(void **)(gDwcLogin+0x24),0);
            *(void **)(gDwcLogin+0x24)=0;
            DwcLogin_FailLogin(2,second[0]);
        } else {
            DwcAuth_FreeResources();
            MI_CpuFill8(&config,0,0x48);
            func_02094688(*(void **)(gDwcLogin+0x10),&config,(func_0204591c(*(unsigned short **)(gDwcLogin+0x10))<<1)+2);
            strcpy(config.text,gDwcLogin+0x251);
            config.alloc=func_0204547c;
            config.tail=Dwc_FreeMemory;
            func_020404dc(&config,*(void **)(gDwcLogin+0x24));
        }
    }
}
