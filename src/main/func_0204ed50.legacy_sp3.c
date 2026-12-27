typedef unsigned short u16;
typedef struct H { unsigned char pad[0xc]; u16 f; } H;
typedef struct { char _pad[0x15]; unsigned char b_15; } state_b15_t;
extern void *DwcMatch_GetWork(void);
extern unsigned int Dwc_GetRandomValue(unsigned int limit);
extern void DwcMatch_HandleNatResult(int code, int, void *info, void *self);
extern int DwcMatch_SendMatchCommand(unsigned char type, void *, int, int, const int *values,
        int count);
extern int func_0204ec90(void *self);
extern int func_02062510(void *);
extern unsigned short func_02062528(void *);
extern u16 func_0206896c(H *);
extern int func_02068990(void *);
extern int func_02068998(state_b15_t *);
extern unsigned short GsServer_GetPort(unsigned short *);
extern int GsServer_GetAddress(void *);
extern int func_02068ca0(void *);
extern unsigned int SOC_GetHostID(void);

int func_0204ed50(int mode, unsigned int value, void *item) {
    int index = *((unsigned char *)DwcMatch_GetWork() + 0x14);
    int flag;
    int result = 0;
    if (mode == 0) {
        char *g = DwcMatch_GetWork();
        value = (*(unsigned int *)(g + 0x200) & 0xffff) |
            (*(u16 *)((char *)DwcMatch_GetWork() + 0x17e) << 16);
        if (func_02068998(item) != 0) {
            int id = GsServer_GetAddress(item);
            if (id != func_02068ca0(*(void **)((char *)DwcMatch_GetWork() + 0xe4))) {
                flag = 1;
            } else {
                *(int *)((char *)DwcMatch_GetWork() + index * 4 + 0x210) = func_02068990(item);
                *(u16 *)((char *)DwcMatch_GetWork() + index * 2 + 0x290) = func_0206896c(item);
                flag = 0;
            }
        } else {
            unsigned int code = (u16)SOC_GetHostID();
            if ((code & 0xffff) == 0xa8c0 ||
                ((code & 0xff) == 0xac && (code & 0xff00) >= 0x1000 && (code & 0xff00) <= 0x1f00) ||
                (code & 0xff) == 0x10) {
                flag = 1;
            } else {
                *(int *)((char *)DwcMatch_GetWork() + index * 4 + 0x210) = GsServer_GetAddress(item);
                *(u16 *)((char *)DwcMatch_GetWork() + index * 2 + 0x290) = GsServer_GetPort(item);
                flag = 0;
            }
        }
        if (flag != 0) {
            *(u16 *)((char *)DwcMatch_GetWork() + 0x17e) = Dwc_GetRandomValue(0x10000);
            *(unsigned int *)((char *)DwcMatch_GetWork() + 0x19c) = value;
        } else {
            int args[2];
            int r;
            args[0] = SOC_GetHostID();
            args[1] = func_02062528(**(void ***)((char *)DwcMatch_GetWork() + 4));
            r = DwcMatch_SendMatchCommand(6, *(void **)((char *)DwcMatch_GetWork() + index * 4 + 0xf4),
                GsServer_GetAddress(item), GsServer_GetPort(item), args, 2);
            *((unsigned char *)DwcMatch_GetWork() + 0x3cd) = 0;
            if (r != 0) return 2;
            *(int *)((char *)DwcMatch_GetWork() + 0x19c) = 0;
        }
        *((unsigned char *)DwcMatch_GetWork() + 0x194) = 0;
        *((unsigned char *)DwcMatch_GetWork() + 0x195) = 0;
        *(u16 *)((char *)DwcMatch_GetWork() + 0x196) = GsServer_GetPort(item);
        *(int *)((char *)DwcMatch_GetWork() + 0x198) = GsServer_GetAddress(item);
    } else {
        *((unsigned char *)DwcMatch_GetWork() + 0x194) = 1;
        *((unsigned char *)DwcMatch_GetWork() + 0x195) = 0;
        *(u16 *)((char *)DwcMatch_GetWork() + 0x196) = 0;
        *(int *)((char *)DwcMatch_GetWork() + 0x198) = 0;
        *(unsigned int *)((char *)DwcMatch_GetWork() + 0x19c) = value;
        flag = 1;
    }
    if (flag != 0) {
        result = func_0204ec90((char *)DwcMatch_GetWork() + 0x194);
    } else {
        int v = func_02062510(**(void ***)((char *)DwcMatch_GetWork() + 4));
        DwcMatch_HandleNatResult(0, v, 0, (char *)DwcMatch_GetWork() + 0x194);
        {
            char *g = DwcMatch_GetWork();
            *(int *)(g + 0x18c) = 0;
            *(int *)(g + 0x190) = 0;
        }
    }
    return result;
}


