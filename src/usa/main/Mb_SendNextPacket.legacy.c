#include <nitro/mi.h>

typedef unsigned short u16;
typedef struct {
    char pad[0x14e8];
    int kinds[15];
} State;
extern State *gMbWork;
extern int Mb_SendGameBlock(void);
extern int Mb_SendGameDescriptor(int);
extern int Mb_SendControlPacket(int a, int b);
int Mb_SendNextPacket(void) {
    u16 masks[5];
    u16 i;
    int result;
    MIi_CpuClear16(0, masks, 10);
    for (i = 1; i <= 15; i++) {
        switch (gMbWork->kinds[i - 1]) {
        case 2: masks[0] |= 1 << i; break;
        case 5: masks[1] |= 1 << i; break;
        case 4: masks[2] |= 1 << i; break;
        case 8: masks[3] |= 1 << i; break;
        case 11: masks[4] |= 1 << i; break;
        }
    }
    if (masks[3]) result = Mb_SendControlPacket(5, masks[3]);
    else if (masks[0]) result = Mb_SendControlPacket(1, masks[0]);
    else if (masks[4]) result = Mb_SendControlPacket(6, masks[4]);
    else if (masks[2]) result = Mb_SendControlPacket(2, masks[2]);
    else if (masks[1]) result = Mb_SendGameDescriptor(masks[1]);
    else result = Mb_SendGameBlock();
    if (result == 21) result = Mb_SendControlPacket(0, 65535);
    return result;
}
