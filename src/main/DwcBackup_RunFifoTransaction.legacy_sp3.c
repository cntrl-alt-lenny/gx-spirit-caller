#include <nitro/os_cache.h>
#include <nitro/os_time.h>
#include <nitro/pxi.h>

typedef unsigned int u32;
typedef unsigned long long u64;
extern u64 _ll_udiv(u64, u64);
extern void WaitByLoop(int count);
extern unsigned short data_0219da70;
extern int data_0219da74;
extern unsigned char data_0219daa0[];
extern void Text_BlitShadowMask(unsigned int src, int x, int y, int size, int tilesPerRow,
        void *dst, int rowBytes);
static inline int send1(u32 a, u32 b, u32 c) {
    if (PXI_SendWordByFifo(4, ((a >> 16) & 0xff) | 0x02002300, 0) < 0) return 0;
    if (PXI_SendWordByFifo(4, (a & 0xffff) | 0x10000, 0) < 0) return 0;
    if (PXI_SendWordByFifo(4, 0x20000, 0) < 0) return 0;
    if (PXI_SendWordByFifo(4, (b & 0xffff) | 0x30000, 0) < 0) return 0;
    if (PXI_SendWordByFifo(4, (c >> 16) | 0x40000, 0) < 0) return 0;
    if (PXI_SendWordByFifo(4, (c & 0xffff) | 0x01050000, 0) < 0) return 0;
    return 1;
}
static inline int send2(u32 a, u32 b, u32 c) {
    if (PXI_SendWordByFifo(4, ((a >> 16) & 0xff) | 0x02002500, 0) < 0) return 0;
    if (PXI_SendWordByFifo(4, (a & 0xffff) | 0x10000, 0) < 0) return 0;
    if (PXI_SendWordByFifo(4, b | 0x20000, 0) < 0) return 0;
    if (PXI_SendWordByFifo(4, (c >> 16) | 0x30000, 0) < 0) return 0;
    if (PXI_SendWordByFifo(4, (c & 0xffff) | 0x01040000, 0) < 0) return 0;
    return 1;
}
static inline int send3(u32 a, u32 b, u32 c) {
    if (PXI_SendWordByFifo(4, (u32)Text_BlitShadowMask | ((u32)data_0219daa0 >> 24), 0) < 0) return 0;
    if (PXI_SendWordByFifo(4, (((u32)data_0219daa0 >> 8) & 0xffff) | 0x10000, 0) < 0) return 0;
    if (PXI_SendWordByFifo(4, (((u32)data_0219daa0 << 8) & 0xff00) | 0x01020000, 0) < 0) return 0;
    return 1;
}
int DwcBackup_RunFifoTransaction(u32 state, u32 a, u32 b, u32 c) {
    int sent = 0;
    u64 start;
    for (;;) {
        if (!sent) {
            data_0219da74 = 0;
            switch (state) {
            case 1:
                sent = send1(a, b, c);
                break;
            case 2: sent = PXI_SendWordByFifo(4, 0x03002000, 0) >= 0; break;
            case 3:
                sent = send2(a, b, c);
                start = OS_GetTick();
                break;
            case 4:
            case 5:
                sent = send3(a, b, c);
                break;
            case 6: sent = PXI_SendWordByFifo(4, 0x03002d00, 0) >= 0; break;
            case 7: sent = PXI_SendWordByFifo(4, 0x03002100, 0) >= 0; break;
            }
        } else if (data_0219da74 == 1) {
            sent = 0;
            if (data_0219da70 == 0) {
            switch (state) {
            case 1: return 1;
            case 2: state = 4; break;
            case 3: state = 5; break;
            case 4:
            case 5:
                DC_InvalidateRange(data_0219daa0, 1);
                if (state == 4) {
                    if (data_0219daa0[0] & 2) state = 3;
                    else return 0;
                } else {
                    if (!(data_0219daa0[0] & 1)) return 1;
                    if ((data_0219daa0[0] & 0x20) || _ll_udiv((OS_GetTick() - start) << 6, 0x82ea) > 4000) state = 6;
                    else WaitByLoop(0x4000);
                }
                break;
            case 6: return 0;
            case 7: return 1;
            }
            } else return 0;
        }
    }
}







