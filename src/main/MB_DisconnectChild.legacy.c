#include <nitro/mi.h>

extern char *gMbWork;
extern int WM_Disconnect(void (*callback)(void *), unsigned int index);
extern void func_020a4b6c(void *ev);
extern void func_020a5d08(int a0);

void MB_DisconnectChild(unsigned int id) {
    int idx;
    int group;
    int offset;
    unsigned int mask;

    WM_Disconnect(func_020a4b6c, id);
    if (id == 0) {
        return;
    }
    if (id >= 16) {
        return;
    }
    idx = id - 1;
    *(unsigned short *)(gMbWork + idx * 2 + 0x148a) = 0;
    MI_CpuFill8((int *)(gMbWork + 0x14a8) + idx, 0, 4);
    MI_CpuFill8(gMbWork + 0x1340 + idx * 22, 0, 22);
    func_020a5d08(id);
    *(unsigned short *)(gMbWork + idx * 2 + 0x1754) = 0;
    group = *(signed char *)(gMbWork + idx + 0x1526);
    if (group != -1) {
        offset = (unsigned char)group * 0x5d4;
        *(unsigned short *)(gMbWork + offset + 0x1d4e) &= ~(1 << id);
        *(unsigned short *)(gMbWork + offset + 0x1d50) |= 1 << id;
        *(signed char *)(gMbWork + (id - 1) + 0x1526) = -1;
        *(unsigned short *)(gMbWork + offset + 0x1d4c) &= ~(1 << id);
    }
    mask = 1 << id;
    if (*(unsigned short *)(gMbWork + 0x1536) & mask) {
        *(unsigned char *)(gMbWork + 0x1535) -= 1;
        *(unsigned short *)(gMbWork + 0x1536) &= ~mask;
    }
    *(int *)(gMbWork + idx * 4 + 0x14e8) = 0;
}
