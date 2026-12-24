#include "../game/ov004_core.h"
#include <nitro/os_format.h>
#include <runtime/string.h>

typedef struct { char pad[0xeb4]; unsigned int flags; } obj_02033718_t;
typedef struct { int f0; unsigned char b4,b5,buf[15],b15,pad[2]; int f18; } Obj_02033d3c;
typedef struct { int active; unsigned char state,mode,data[18],ctx[16]; } elem_02033d78_t;
extern char *func_0202c06c(int id);
extern void *func_02032638(void);
extern int func_020336c8(obj_02033718_t *, int, int);
extern void func_020337d8(int,int,int);
extern void func_02033cec(Obj_02033d3c *,void *,int);
extern void func_02033d28(elem_02033d78_t *,int);
extern void func_ov004_021cddf0(int);
extern int func_ov004_021d86ac(void *,char *,int);
extern int data_02103fcc[];
struct G594c { char pad[0x58]; unsigned short value; }; extern struct G594c data_0210586c;
extern char *data_ov004_02209c60[];
extern char data_ov004_02209d28[],data_ov004_02209db0[],data_ov004_02209dbc[],data_ov004_02209dc8[],data_ov004_02209dd4[];
extern char data_ov004_02209de0[],data_ov004_02209df4[],data_ov004_02209e08[],data_ov004_02209e1c[],data_ov004_02209e34[];
extern int data_ov004_02291388[];

static inline int total(int count, int base) { count *= 1000; return count + base; }
struct Widget { Obj_02033d3c obj; char tail[0xc]; };
/* The overlay state with the five widgets this screen keeps behind it. */
struct RecordScreen { Ov004State state; char pad264[0x18]; struct Widget widget[5]; };
extern int func_ov004_021d3e64(Ov004State *);
void func_ov004_021d4d2c(struct RecordScreen *p) {
    char buf[256];
    int flag;
    int value;
    Ov004Scene *base;
    if (p->state.entered) { p->state.entered=0; flag=1; } else flag=0;
    if (flag) {
        func_ov004_021d86ac(data_ov004_02291388,func_0202c06c(0x66c),3);
        func_ov004_021cddf0(0);
        func_020337d8((int)func_02032638(),2,0x7530);
        func_02033cec(&p->widget[0].obj,data_ov004_02209db0,data_ov004_0220b2a0.choices[0]+1000);
        func_02033cec(&p->widget[1].obj,data_ov004_02209dbc,data_02103fcc[13]);
        func_02033cec(&p->widget[2].obj,data_ov004_02209d28,total(data_ov004_0220b2a0.choices[2],data_0210586c.value));
        func_02033cec(&p->widget[3].obj,data_ov004_02209dc8,data_ov004_0220b2a0.unk3cc8);
        func_02033cec(&p->widget[4].obj,data_ov004_02209dd4,data_ov004_0220b2a0.choices[1]);
        func_02033d28((elem_02033d78_t *)&p->widget[0],5);
        p->state.message=0;
    }
    if (p->state.message==0) {
        base = &data_ov004_0220b2a0;
        OS_SPrintf(buf,data_ov004_02209de0,data_ov004_0220b2a0.choices[0]+1000);
        if (data_ov004_0220b2a0.choices[1]==0) {
            strcat(buf,data_ov004_02209df4);
            strcat(buf,data_ov004_02209c60[data_02103fcc[13]]);
        } else {
            strcat(buf,data_ov004_02209e08);
            strcat(buf,data_ov004_02209c60[data_02103fcc[13]]);
            strcat(buf,data_ov004_02209e1c);
        }
        if (base->choices[3]==0) strcat(buf,data_ov004_02209e34);
        p->state.message=func_020336c8(func_02032638(),2,(int)buf);
    }
    func_ov004_021d3e64(&p->state);
}
