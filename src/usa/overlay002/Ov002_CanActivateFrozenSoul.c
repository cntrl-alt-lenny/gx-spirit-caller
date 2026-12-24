/* Ov002_CanActivateFrozenSoul: t = self->b0 (player); a = cf08c row[t]; b = cf08c
 * row[1-t]; return (a + 0x7d0 <= b). */
#include "ov002_core.h"

int Ov002_CanActivateFrozenSoul(struct Ov002Self *self)
{
    int t = self->b0;
    int a = *(int *)(data_ov002_022cf08c + (t & 1) * 0x868);
    int b = *(int *)(data_ov002_022cf08c + ((1 - t) & 1) * 0x868);
    return (a + 0x7d0) <= b;
}
