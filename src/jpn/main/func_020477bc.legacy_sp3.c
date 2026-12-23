#include <runtime/string_compare.h>

typedef unsigned char u8;
typedef struct { unsigned int a,b,c; } Tri;
typedef struct { char pad[0x10]; Tri hdr; int f1c; unsigned int f20; char pad1[0x18]; int f3c; } Obj;
typedef struct { char pad[0x108]; int x108; char pad10c[0xcc]; int x1d8; } Conn;
typedef struct { int words[0x81]; } Result;
typedef void (*ResultCb)(Conn **pp, Result *res, void *user);
extern char *data_0219db98;
extern int data_0219db94;
extern void (*data_0219db9c)(void *,void *,int);
extern void DWCi_Acc_LoginIdToUserName(void *a0, unsigned int a1, char *a2);
extern void DWCi_Acc_SetLoginIdToUserData(Obj *self, Tri *src, int val);
extern int func_02055b90(Conn **pp, int code, char *buf);
extern int func_02055bfc(Conn **pp, void *buf, int a2, int a3, ResultCb cb, void *user);
extern void func_02055db4(char *obj);
extern int func_02047f44(int param);
extern void func_02047b94(void *cb, int arg);
extern int func_02047e14(int a, int b, int unused, int d);
void func_020477bc(Conn **pp, Result *res, void *user) {
    char first[21];
    char second[21];
    char third[21];
    char *g;
    if (res->words[0] != 0) return;
    if (*(int *)(data_0219db98+4)==3) {
        if (*(signed char *)((char *)res+0x8e)==0) {
            DWCi_Acc_LoginIdToUserName(*(char **)(data_0219db98+0x1c)+4, *(unsigned int *)(data_0219db98+0xc), first);
            if (func_02047f44(func_02055b90(pp,0x705,first))) return;
            *(int *)(data_0219db98+4)=4;
            if (func_02047f44(func_02055bfc(pp,(void *)res->words[1],0,0,func_020477bc,0))) return;
        } else {
            func_02055db4((char *)pp);
            func_02047b94((void *)func_02047e14,0);
            *(int *)(data_0219db98+4)=1;
        }
    } else if (*(int *)(data_0219db98+4)==4) {
        DWCi_Acc_LoginIdToUserName(*(char **)(data_0219db98+0x1c)+4, *(unsigned int *)(data_0219db98+0xc), second);
        if (strcmp((u8 *)res+0x8e,(u8 *)second)==0) {
            DWCi_Acc_LoginIdToUserName(data_0219db98+0x3c,*(unsigned int *)(data_0219db98+0xc),third);
            DWCi_Acc_SetLoginIdToUserData(*(Obj **)(data_0219db98+0x1c),(Tri *)(data_0219db98+0x3c),res->words[1]);
            func_02055db4((char *)pp);
            g=data_0219db98;
            data_0219db9c(g+0x48,g+0x148,data_0219db94);
        } else {
            if (func_02047f44(func_02055bfc(pp,(void *)res->words[1],0,0,func_020477bc,0))) return;
        }
    }
}
