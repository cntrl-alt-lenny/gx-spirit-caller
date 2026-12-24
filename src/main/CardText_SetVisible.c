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
extern State gCardText;
extern char gTextPalette[], data_020c6ca8[], data_020c6cc0[], data_020c6cdc[];
extern int Layer_IsOnSubEngine(int x);
extern int Layer_GetPlaneBit(int sel);
extern void Layer_SetScroll(unsigned int layer, unsigned int x, unsigned int y);
extern int Layer_GetTiles(int sel);
extern int Layer_GetMap(int sel);
extern void *File_Load(void *name, int type, int flags);
extern int GraphicsLoad_Init(Obj *o);
extern int GraphicsLoad_Run(Obj *o);
extern void Task_Invoke(void *p);
extern int Link_GetKind(void);
void CardText_SetVisible(int active) {
    gCardText.active = active;
    if (Layer_IsOnSubEngine(gCardText.layer1)) {
        u32 enabled = *(volatile u32 *)0x04001000 & 0x1f00;
        int a = Layer_GetPlaneBit(gCardText.layer1);
        int b = Layer_GetPlaneBit(gCardText.layer2);
        enabled = (enabled >> 8) & ~(a | b);
        *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & ~0x1f00) | (enabled << 8);
    } else {
        u32 enabled = *(volatile u32 *)0x04000000 & 0x1f00;
        int a = Layer_GetPlaneBit(gCardText.layer1);
        int b = Layer_GetPlaneBit(gCardText.layer2);
        enabled = (enabled >> 8) & ~(a | b);
        *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & ~0x1f00) | (enabled << 8);
    }
    if (!gCardText.active) return;
    gCardText.x = -1;
    gCardText.y = -1;
    Layer_SetScroll(gCardText.layer1, 0, 0);
    MIi_CpuClearFast(0, Layer_GetTiles(gCardText.layer1), 0x20);
    MIi_CpuClearFast(0, Layer_GetMap(gCardText.layer1), 0x600);
    Layer_SetScroll(gCardText.layer2, -4, 0);
    MIi_CpuClearFast(0, Layer_GetMap(gCardText.layer2), 0x600);
    if (Layer_IsOnSubEngine(gCardText.layer1)) {
        GXS_LoadBGPltt(gTextPalette, 0, 0x20);
        GXS_LoadBGPltt(gTextPalette, 0x20, 0x20);
    } else {
        GX_LoadBGPltt(gTextPalette, 0, 0x20);
        GX_LoadBGPltt(gTextPalette, 0x20, 0x20);
    }
    {
        Obj o;
        void *p = File_Load(data_020c6ca8, 4, 0);
        GraphicsLoad_Init(&o);
        o.resource = p;
        o.layer = (unsigned short)gCardText.layer1;
        o.unk8 = -1;
        o.flags = 0x5200;
        o.position = 0x80;
        GraphicsLoad_Run(&o);
        Task_Invoke(p);
    }
    if (Link_GetKind()) {
        Obj o;
        void *p = File_Load(Link_GetKind() == 2 ? data_020c6cc0 : data_020c6cdc, 4, 0);
        GraphicsLoad_Init(&o);
        o.resource = p;
        o.layer = (unsigned short)gCardText.layer1;
        o.unk8 = -1;
        o.flags = 0x20;
        o.position = 0xa0;
        GraphicsLoad_Run(&o);
        Task_Invoke(p);
    }
    gCardText.status = -1;
    gCardText.ready = gCardText.status > 0;
}


