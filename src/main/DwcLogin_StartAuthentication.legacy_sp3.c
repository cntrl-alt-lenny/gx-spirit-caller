#include <nitro/mi.h>
#include <nitro/os_time.h>
#include <runtime/string.h>

typedef unsigned int u32;
typedef unsigned long long u64;
typedef struct { u32 a,b,c; } Tri;
typedef struct Config {
    unsigned short name[26];
    char text[12];
    void *(*alloc)(int, int);
    void (*free)(int, void *, int);
} Config;
extern char *gDwcLogin;
extern int data_0219dc74;
extern void *data_0219dc7c;
extern int DWCi_Acc_IsAuthentic(void *p);
extern int DWCi_Acc_IsValidLoginId(void *login);
extern int DWCi_Acc_CheckConsoleUserId(void *p);
extern void DWCi_Acc_CreateTempLoginId(void *self);
extern void DWCi_Acc_LoginIdToUserName(void *login, unsigned int, char *out);
extern void DWCi_Acc_SetPlayerId(void *, int value);
extern int func_020459c4(unsigned short *arr);
extern void func_02094688(const void *, void *, unsigned int);
extern void *func_020454cc(int, int);
extern void Dwc_FreeMemory(int, void *, int);
extern void *func_020454ac(int,int,int);
extern int func_0204052c(Config *config, void *arg);
void DwcLogin_StartAuthentication(void *cb, int arg) {
    Config config;
    void *handle;
    u64 result;
    MI_CpuFill8(&config,0,0x48);
    data_0219dc7c=cb;
    data_0219dc74=arg;
    if (DWCi_Acc_IsAuthentic(*(void **)(gDwcLogin+0x1c))) {
        DWCi_Acc_LoginIdToUserName(*(char **)(gDwcLogin+0x1c)+0x10,*(u32 *)(*(char **)(gDwcLogin+0x1c)+0x24),gDwcLogin+0x248);
    } else {
        if (!DWCi_Acc_IsValidLoginId(gDwcLogin+0x3c)) {
            if (DWCi_Acc_CheckConsoleUserId(*(char **)(gDwcLogin+0x1c)+4))
                *(Tri *)(gDwcLogin+0x3c)=*(Tri *)(*(char **)(gDwcLogin+0x1c)+4);
            else DWCi_Acc_CreateTempLoginId(gDwcLogin+0x3c);
        } else {
            DWCi_Acc_SetPlayerId(gDwcLogin+0x3c,(int)((OS_GetTick()*0x5d588b656c078965ULL+0x269ec3ULL)>>32));
        }
        DWCi_Acc_LoginIdToUserName(gDwcLogin+0x3c,*(u32 *)(gDwcLogin+0xc),gDwcLogin+0x248);
    }
    func_02094688(*(void **)(gDwcLogin+0x10),&config,(func_020459c4(*(unsigned short **)(gDwcLogin+0x10))<<1)+2);
    strcpy(config.text,gDwcLogin+0x251);
    config.alloc=func_020454cc;
    config.free=Dwc_FreeMemory;
    handle=func_020454ac(0,0x1c10,4);
    *(void **)(gDwcLogin+0x24)=handle;
    *(u64 *)(gDwcLogin+0x28)=OS_GetTick();
    func_0204052c(&config,handle);
}


