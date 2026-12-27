/* Ov002_CanActivateCardDestruction: gate on Ov002_CountHandExceptSource's result vs the
 * cf09c counter for self's own player, else fall back to checking the
 * OTHER player's cf098 counter. */
#include "ov002_core.h"

extern int Ov002_CountHandExceptSource(struct Ov002Self *self, int arg1);

int Ov002_CanActivateCardDestruction(struct Ov002Self *self) {
    int result = Ov002_CountHandExceptSource(self, self->b0);
    int raw = self->b0;
    int bit = raw & 1;
    unsigned int n = *(unsigned int *)((char *)data_ov002_022cf09c + bit * 0x868);
    if (n < (unsigned int)result) {
        return 0;
    }
    if (result != 0) {
        goto success;
    }
    if (*(int *)(data_ov002_022cf098 + ((1 - raw) & 1) * 0x868) == 0) {
        return 0;
    }
success:
    return 1;
}
