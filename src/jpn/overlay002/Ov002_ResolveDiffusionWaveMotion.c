#include "ov002_core.h"

typedef unsigned char u8;
typedef unsigned short u16;

extern int Ov002_IsTargetStillThere(struct Ov002Self *self, int a, unsigned int *out);
extern int func_ov002_02257564(struct Ov002Self *self, int a, int b);
extern int func_ov002_021d5918(struct Ov002Self *self, int a, int b, u16 f0, u16 c5, u16 c6);
extern void Ov002_AddPlayerEffect(int a, int f0, int b, int c);

int Ov002_ResolveDiffusionWaveMotion(struct Ov002Self *self) {
    unsigned int packed;
    if (Ov002_IsTargetStillThere(self, 0, &packed) != 0) {
        int byte0 = packed & 0xff;
        int byte1 = ((unsigned short)packed >> 8) & 0xff;
        if (func_ov002_02257564(self, byte0, byte1) != 0) {
            func_ov002_021d5918(self, byte0, byte1, self->f0, 2, 1);
            Ov002_AddPlayerEffect(byte0, self->f0, 1, 0);
        }
    }
    return 0;
}
