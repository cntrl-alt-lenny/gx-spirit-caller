#include "../game/match_record.h"

typedef unsigned short u16;
typedef struct H { unsigned char pad[0xc]; u16 f; } H;
typedef struct { char _pad[0x15]; unsigned char b_15; } state_b15_t;
extern unsigned int Dwc_GetRandomValue(unsigned int);
extern void DwcMatch_HandleNatResult(int, int, void *, void *);
extern int func_0204ea5c(unsigned char, void *, int, int, const int *, int);
extern int func_0204ec1c(void *);
extern int func_0206249c(void *);
extern unsigned short func_020624b4(void *);
extern u16 func_020688f8(H *);
extern int func_0206891c(void *);
extern int func_02068924(state_b15_t *);
extern unsigned short GsServer_GetPort(unsigned short *);
extern int GsServer_GetAddress(void *);
extern int func_02068c2c(void *);
extern unsigned int SOC_GetHostID(void);

int func_0204ecdc(int mode, unsigned int value, void *item) {
    int index = DwcMatch_GetWork()->unk14;
    int flag;
    int result = 0;
    if (mode == 0) {
        char *g = (char *)DwcMatch_GetWork();
        value = (*(unsigned int *)(g + 0x1f8) & 0xffff) |
            (DwcMatch_GetWork()->unk176 << 16);
        if (func_02068924(item) != 0) {
            int id = GsServer_GetAddress(item);
            if (id != func_02068c2c(*(void **)((char *)DwcMatch_GetWork() + 0xe4))) {
                flag = 1;
            } else {
                *(int *)((char *)DwcMatch_GetWork() + index * 4 + 0x208) = func_0206891c(item);
                *(u16 *)((char *)DwcMatch_GetWork() + index * 2 + 0x288) = func_020688f8(item);
                flag = 0;
            }
        } else {
            unsigned int code = (u16)SOC_GetHostID();
            if ((code & 0xffff) == 0xa8c0 ||
                ((code & 0xff) == 0xac && (code & 0xff00) >= 0x1000 && (code & 0xff00) <= 0x1f00) ||
                (code & 0xff) == 0x10) {
                flag = 1;
            } else {
                *(int *)((char *)DwcMatch_GetWork() + index * 4 + 0x208) = GsServer_GetAddress(item);
                *(u16 *)((char *)DwcMatch_GetWork() + index * 2 + 0x288) = GsServer_GetPort(item);
                flag = 0;
            }
        }
        if (flag != 0) {
            DwcMatch_GetWork()->unk176 = Dwc_GetRandomValue(0x10000);
            *(unsigned int *)((char *)DwcMatch_GetWork() + 0x194) = value;
        } else {
            int args[2];
            int r;
            args[0] = SOC_GetHostID();
            args[1] = func_020624b4(**(void ***)((char *)DwcMatch_GetWork() + 4));
            r = func_0204ea5c(6, *(void **)((char *)DwcMatch_GetWork() + index * 4 + 0xf4),
                GsServer_GetAddress(item), GsServer_GetPort(item), args, 2);
            DwcMatch_GetWork()->unk3c5 = 0;
            if (r != 0) return 2;
            DwcMatch_GetWork()->unk194 = 0;
        }
        DwcMatch_GetWork()->unk18c = 0;
        DwcMatch_GetWork()->unk18d = 0;
        DwcMatch_GetWork()->unk18e = GsServer_GetPort(item);
        DwcMatch_GetWork()->unk190 = GsServer_GetAddress(item);
    } else {
        DwcMatch_GetWork()->unk18c = 1;
        DwcMatch_GetWork()->unk18d = 0;
        DwcMatch_GetWork()->unk18e = 0;
        DwcMatch_GetWork()->unk190 = 0;
        *(unsigned int *)((char *)DwcMatch_GetWork() + 0x194) = value;
        flag = 1;
    }
    if (flag != 0) {
        result = func_0204ec1c((char *)DwcMatch_GetWork() + 0x18c);
    } else {
        int v = func_0206249c(**(void ***)((char *)DwcMatch_GetWork() + 4));
        DwcMatch_HandleNatResult(0, v, 0, (char *)DwcMatch_GetWork() + 0x18c);
        {
            char *g = (char *)DwcMatch_GetWork();
            *(int *)(g + 0x184) = 0;
            *(int *)(g + 0x188) = 0;
        }
    }
    return result;
}
