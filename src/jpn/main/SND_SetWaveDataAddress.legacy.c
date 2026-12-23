#include <nitro/os_cache.h>

extern void func_020951f0(void);
extern void func_020951dc(void);

void SND_SetWaveDataAddress(char *param0, int param1, int param2) {
    func_020951f0();
    *(int *)(param0 + param1 * 4 + 0x3c) = param2;
    DC_StoreRange(param0 + 0x3c + param1 * 4, 4);
    func_020951dc();
}
