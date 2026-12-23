#include <nitro/gx_load.h>
#include <nitro/mi.h>

typedef unsigned int u32;
typedef struct {
    void *resource;
    int unk4;
    int unk8;
    u32 flags;
    short position;
    unsigned short unk12;
    unsigned short layer : 4;
    unsigned short rest : 12;
    char pad[0x12];
} Obj;
typedef struct {
    int active, status;
    char pad8[0x14];
    int x, y, ready;
    char pad28[0x40];
    int layer1, layer2;
} State;
extern State data_0219ac68;
extern char data_020b4634[], data_020c6bc8[], data_020c6be0[], data_020c6bfc[];
extern int func_0202c6dc(int x);
extern int func_0202c71c(int sel);
extern void func_0202c794(unsigned int layer, unsigned int x, unsigned int y);
extern int func_0201d4dc(int sel);
extern int func_0201d460(int sel);
extern void *func_02006bf0(void *name, int type, int flags);
extern int func_0201d428(Obj *o);
extern int func_0201e564(Obj *o);
extern void Task_Invoke(void *p);
extern int func_02034734(void);
void func_0202c96c(int active) {
    data_0219ac68.active = active;
    if (func_0202c6dc(data_0219ac68.layer1)) {
        u32 enabled = *(volatile u32 *)0x04001000 & 0x1f00;
        int a = func_0202c71c(data_0219ac68.layer1);
        int b = func_0202c71c(data_0219ac68.layer2);
        enabled = (enabled >> 8) & ~(a | b);
        *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & ~0x1f00) | (enabled << 8);
    } else {
        u32 enabled = *(volatile u32 *)0x04000000 & 0x1f00;
        int a = func_0202c71c(data_0219ac68.layer1);
        int b = func_0202c71c(data_0219ac68.layer2);
        enabled = (enabled >> 8) & ~(a | b);
        *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & ~0x1f00) | (enabled << 8);
    }
    if (!data_0219ac68.active) return;
    data_0219ac68.x = -1;
    data_0219ac68.y = -1;
    func_0202c794(data_0219ac68.layer1, 0, 0);
    MIi_CpuClearFast(0, func_0201d4dc(data_0219ac68.layer1), 0x20);
    MIi_CpuClearFast(0, func_0201d460(data_0219ac68.layer1), 0x600);
    func_0202c794(data_0219ac68.layer2, -4, 0);
    MIi_CpuClearFast(0, func_0201d460(data_0219ac68.layer2), 0x600);
    if (func_0202c6dc(data_0219ac68.layer1)) {
        GXS_LoadBGPltt(data_020b4634, 0, 0x20);
        GXS_LoadBGPltt(data_020b4634, 0x20, 0x20);
    } else {
        GX_LoadBGPltt(data_020b4634, 0, 0x20);
        GX_LoadBGPltt(data_020b4634, 0x20, 0x20);
    }
    {
        Obj o;
        void *p = func_02006bf0(data_020c6bc8, 4, 0);
        func_0201d428(&o);
        o.resource = p;
        o.layer = (unsigned short)data_0219ac68.layer1;
        o.unk8 = -1;
        o.flags = 0x5200;
        o.position = 0x80;
        func_0201e564(&o);
        Task_Invoke(p);
    }
    if (func_02034734()) {
        Obj o;
        void *p = func_02006bf0(func_02034734() == 2 ? data_020c6be0 : data_020c6bfc, 4, 0);
        func_0201d428(&o);
        o.resource = p;
        o.layer = (unsigned short)data_0219ac68.layer1;
        o.unk8 = -1;
        o.flags = 0x20;
        o.position = 0xa0;
        func_0201e564(&o);
        Task_Invoke(p);
    }
    data_0219ac68.status = -1;
    data_0219ac68.ready = data_0219ac68.status > 0;
}


