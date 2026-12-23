#include <nitro/mi.h>
#include <nitro/os_time.h>
#include <runtime/string.h>

typedef unsigned int u32;
typedef unsigned long long u64;
typedef struct { u32 a,b,c; } Tri;
typedef struct Config {
    unsigned short name[26];
    char text[12];
    void *(*alloc)(void *, unsigned int);
    void (*free)(int,int,int);
} Config;
extern char *data_0219dc78;
extern int data_0219dc74;
extern void *data_0219dc7c;
extern int DWCi_Acc_IsAuthentic(void *p);
extern int DWCi_Acc_IsValidLoginId(void *p);
extern int DWCi_Acc_CheckConsoleUserId(void *p);
extern void DWCi_Acc_CreateTempLoginId(void *self);
extern void DWCi_Acc_LoginIdToUserName(void *, unsigned int, char *);
extern void DWCi_Acc_SetPlayerId(void *, int);
extern int func_020459c4(unsigned short *arr);
extern void func_02094688(const void *, void *, unsigned int);
extern void *func_020454cc(void *, unsigned int);
extern void func_0204548c(int,int,int);
extern void *func_020454ac(int,int,int);
extern int func_0204052c(Config *config, void *arg);
void func_02047c08(void *cb, int arg) {
    Config config;
    void *handle;
    u64 result;
    MI_CpuFill8(&config,0,0x48);
    data_0219dc7c=cb;
    data_0219dc74=arg;
    if (DWCi_Acc_IsAuthentic(*(void **)(data_0219dc78+0x1c))) {
        DWCi_Acc_LoginIdToUserName(*(char **)(data_0219dc78+0x1c)+0x10,*(u32 *)(*(char **)(data_0219dc78+0x1c)+0x24),data_0219dc78+0x248);
    } else {
        if (!DWCi_Acc_IsValidLoginId(data_0219dc78+0x3c)) {
            if (DWCi_Acc_CheckConsoleUserId(*(char **)(data_0219dc78+0x1c)+4))
                *(Tri *)(data_0219dc78+0x3c)=*(Tri *)(*(char **)(data_0219dc78+0x1c)+4);
            else DWCi_Acc_CreateTempLoginId(data_0219dc78+0x3c);
        } else {
            DWCi_Acc_SetPlayerId(data_0219dc78+0x3c,(int)((OS_GetTick()*0x5d588b656c078965ULL+0x269ec3ULL)>>32));
        }
        DWCi_Acc_LoginIdToUserName(data_0219dc78+0x3c,*(u32 *)(data_0219dc78+0xc),data_0219dc78+0x248);
    }
    func_02094688(*(void **)(data_0219dc78+0x10),&config,(func_020459c4(*(unsigned short **)(data_0219dc78+0x10))<<1)+2);
    strcpy(config.text,data_0219dc78+0x251);
    config.alloc=func_020454cc;
    config.free=func_0204548c;
    handle=func_020454ac(0,0x1c10,4);
    *(void **)(data_0219dc78+0x24)=handle;
    *(u64 *)(data_0219dc78+0x28)=OS_GetTick();
    func_0204052c(&config,handle);
}


