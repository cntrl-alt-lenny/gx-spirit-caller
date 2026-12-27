#include "ov002_core.h"

extern int Ov002_CountHandExceptSource(struct Ov002Self *self, int player);

int Ov002_CanActivateGamble(struct Ov002Self *self) {
    int player = self->b0;
    if (*(unsigned int *)((char *)data_ov002_022cf178 + ((1 - player) & 1) * 0x868) < 6) {
        return 0;
    }
    if (Ov002_CountHandExceptSource(self, player) > 2) {
        return 0;
    }
    int result2 = Ov002_CountHandExceptSource(self, self->b0);
    unsigned int count = *(unsigned int *)((char *)data_ov002_022cf17c + (self->b0 & 1) * 0x868);
    return count >= (unsigned int)(5 - result2);
}
